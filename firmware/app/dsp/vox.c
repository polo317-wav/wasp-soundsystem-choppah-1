/* SPDX-License-Identifier: MPL-2.0 */
/* WASP: the voice player (vox.h) */
#include "vox.h"
#include "brk.h"
#include "brk_math.h"
/* (the flash is full: what runs once a block, a slice or a voice is built for size, BRK_COLD; the per-sample code at -O2) */

static const int16_t VSTEP[89] = {7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60,
    66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598,
    658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026,
    4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350,
    22385, 24623, 27086, 29794, 32767};
static const int8_t VADJ[8] = {-1, -1, -1, -1, 2, 4, 6, 8};

static const uint8_t *vd;                /* the voice: its ADPCM, length, rate, slices, bars, each slice's decoder state */
static uint32_t v_len, v_rate, v_ns, v_bars = 2u;
static uint32_t v_sl[VOX_SLICES + 1];
static int16_t v_pred[VOX_SLICES];
static uint8_t v_idx[VOX_SLICES];
/* a measured voice (its BPM, each slice's 16th at it): 0 none, the slices then shared evenly over its bars */
static float v_bpm;
static uint8_t v_st[VOX_SLICES];         /* (measured) each slice's own 16th in its loop (rising; WASP: in place of a
                                          * table a 16th, 256 B, for the black keys' room) */
static uint8_t v_p16[VOX_SLICES];        /* each slice's 16ths (to the next one's) */
static volatile uint8_t v_ok;            /* (the voice whole, vox_set done with it: the render, an interrupt, reads it only then) */
static volatile uint32_t v_gen;          /* (bumped by vox_set: the render drops voices of an older one) */
/* WASP: the decoder's state every cp_i samples (REVERSE reads backwards: a piece decoded forwards from the nearest,
 * played from its end; a voice turned forwards again from there) */
#define VOX_CP 72u
static int16_t cp_pred[VOX_CP];
static uint8_t cp_idx[VOX_CP];
static uint32_t cp_i = 1u;

/* The stretch: a voice at another tempo than its own keeps its pitch by grains. A scout reads the slice at the tempo's
 * speed (its own BPM to the track's), decoding as it goes; every VG_HOP samples a grain begins where the scout is (its
 * decoder's state copied: ADPCM reads forwards only, so a grain can only begin where a decoder stands) and reads on at
 * the pitch's speed for VG_LEN samples under a Hann window; two at a time, half a grain apart, sum to 1. The slice's
 * first grain begins at its window's top, so its attack is heard whole. */
#define VG_LEN 1764u                     /* a grain: 40 ms */
#define VG_HOP (VG_LEN / 2u)
#define VG_COS 0.9999936564536084f       /* (the window's step: 2 pi / VG_LEN, turned each sample) */
#define VG_SIN 0.003561888900953216f
typedef struct {
    uint32_t at, left;                   /* the next sample to decode; the samples it has left */
    int32_t pred, idx;
    float s0, s1, fr, c, s;              /* two samples, between them; the window's cos and sin (w = (1 - c) / 2) */
    uint8_t on;
} vg_t;
typedef struct {
    uint32_t gen, end;                   /* where the slice stops */
    int32_t k;
    int32_t left;                        /* the GATE: samples before it closes, -1 open */
    float g, gt, gd;                     /* the gain, its target and step */
    uint8_t on, gran;                    /* stretched by grains (else h[0] alone reads it, at the pitch's speed) */
    uint8_t rev;                         /* (WASP) REVERSE: read backwards from rpos down to rlo */
    vg_t h[2];
    uint32_t sat, hc;                    /* the scout: its next sample, the samples since the last grain began */
    int32_t spred, sidx, slast;
    float spos;                          /* where the slice is at the tempo (in its samples) */
    float rpos;                          /* (backwards) where it reads */
    uint32_t rlo;                        /* (backwards) where it stops */
    float amp, pm;                       /* (WASP) its own level (a roll's repeat) and pitch (RANDOM, FREEZE) */
    float f1, f2;                        /* (WASP) its FILTER's state */
    float ch;                            /* (WASP) CRUSH: the sample held, */
    uint32_t cn;                         /* the samples it is held for still */
} vv_t;
static vv_t vv[2];
static uint32_t vv_last;                 /* the voice begun last */
static volatile int32_t q_key = -1, q_up = -1;   /* a press waiting for the render (slice), its count; a release */
static volatile uint32_t q_n, q_up_n;
static uint32_t r_n, r_up_n;
static volatile float p_lvl = 0.8f, p_ratio = 1.0f, p_gate = 1.0f;
static volatile uint32_t p_mode;
static volatile int32_t s_slice = -1;
static volatile float s_pos;
static float r_rs = 1.0f, r_rp = 1.0f;   /* the render's: the scout's and the grains' speeds (the voice's samples a sample) */
/* the render's own: the key held (-1 none), waiting for the next 16th (pend), the 16ths since it began; the clock */
static int32_t r_key = -1, r_pend = -1;
/* (23 Dec 2026, DJ Poloch 23: "die Vocal samples noch lauter": every voice brought to one loudness as it is
 * set, 4 to 10 dB up, a quiet one more; what goes over VOX_KNEE is bent softly under 1 (vox_render), never cut) */
#define VOX_LOUD 0.355f                  /* (the RMS aimed at, full scale 1: -9 dB) */
#define VOX_GMIN 1.6f
#define VOX_GMAX 3.2f
static float v_gain = VOX_GMIN;
#define VOX_KNEE 0.6f
static uint8_t r_tap;                    /* (the key waiting let go already: one hit, as the break's keys) */
static uint32_t r_kst, r_step = 0xFFFFFFFFu, r_seq = 0xFFFFFFFFu;
static int r_play;
/* WASP (25 Dec 2026): the pattern's lane (vox_lane), its key down (r_lkey, since r_lst); what is played, to be written:
 * a ring the render fills and the main loop empties */
static const uint8_t *volatile p_ln;
static volatile uint8_t p_lgen, p_rec, e_w, e_r;
static volatile uint8_t e_q[8][2];
static uint8_t r_lgen, r_rkey;           /* (r_rkey: the key held was written: its release too) */
static int32_t r_lkey = -1;
static uint32_t r_lst, r_pat;

/* WASP: the black keys on the voice. Their settings (vox_padcfg), the pads held (vox_pads), the render's state */
typedef struct {
    float roll16[3], roll_lvl, roll_dec; /* each roll pad's length in 16ths; its repeats' level, their decay */
    float frz_pm, half, stop16, spin16;  /* FREEZE's pitch; HALF's speed; the tape's stop and spin back, in 16ths */
    float gate16, gate_len, rnd_amt, rnd_pit;   /* GATE's length in 16ths, how much of it open; RANDOM's chance, pitch */
    float flt_t, flt_r, flt_s;           /* the FILTER pad's throw */
    uint8_t frz_sh, keep;                /* FREEZE: the slice's 1 / 2^frz_sh; HALF keeps the pitch */
} vpc_t;
static volatile vpc_t pc = {{2.0f, 1.0f, 0.5f}, 1.0f, 0.0f, 1.0f, 0.5f, 16.0f, 2.0f, 1.0f, 0.5f, 0.5f, 0.0f, -0.6f, 0.5f,
                            0.5f, 0u, 1u};
static volatile uint32_t p_pads;
static volatile uint32_t fx_sl;          /* (VOICE FX) SLICER, DELAY, FILTER, CRUSH */
static volatile float fx_dl, fx_fl, fx_cr;
static uint32_t r_pads;                  /* the pads as the render last saw them */
static int32_t r_roll = -1, r_rk = -1;   /* the roll pad rolling, the slice it rolls */
static int32_t r_rnext = -1;             /* samples to its next repeat; -1: waiting for the next 16th */
static uint32_t r_rn;                    /* repeats so far */
static int32_t f_k = -1, f_next;         /* FREEZE: the slice looping (-1 none), samples to its next turn */
static float r_half = 1.0f, r_tape = 1.0f, r_tg = 1.0f, d_send;   /* HALF's and the tape's speeds, the tape's gain, DUB's send */
static float fl_s, fa1, fa2, fa3, fk;    /* the FILTER: where its throw is, its coefficients */
static uint8_t fl_on, fl_hp;
static float g_p, g_open, g_ph;          /* GATE: its length and open part (samples), where in it the block starts */
static uint32_t r_rng = 0x5EED2317u;
static uint32_t r_free;                  /* (stopped: the GATE's own clock) */
static int32_t r_lastk = -1;             /* the slice begun last */
/* (a loop kept as written: clang unrolls the small ones at -O2, and the flash is full) */
#if defined(__clang__)
#define VF_ROLLED _Pragma("clang loop unroll(disable)")
#else
#define VF_ROLLED
#endif
/* WASP: VOICE FX's kinds of FILTER (vox_filter): up to three TPT state-variables (Simper's), one after another, or
 * (VOWEL) side by side; on the voice's own buffer, so its state runs on from slice to slice */
static volatile uint32_t p_vk;           /* asked: the kind, how much */
static volatile float p_va;
static uint32_t vf_k, vf_n;              /* sounding: the kind, its sections; how much; the last worked out; wet 0..1 */
static float vf_a, vf_was = -9.0f, vf_wet;
static struct { float a1, a2, a3, m0, m1, m2, s1, s2; } vf_s[3];
static float vf_drv, vf_out, vf_eh, vf_ef;   /* (MEGA) its drive, its level after; (DE-ESS) the highs' level, the whole's */
#define PB(p) (1u << (p))
#define PADS_HOLD (PB(PAD_FREEZE) | PB(PAD_HALF) | PB(PAD_TAPESTOP))   /* (the sequence waits while they hold) */

static int32_t vdec(int32_t *pred, int32_t *idx, uint32_t i)   /* sample i's nibble, the decoder moved on */
{
    uint32_t code = vd[i >> 1] >> ((i & 1u) * 4u) & 15u;
    int32_t st = VSTEP[*idx], diff = st >> 3;
    if (code & 4u)
        diff += st;
    if (code & 2u)
        diff += st >> 1;
    if (code & 1u)
        diff += st >> 2;
    *pred += code & 8u ? -diff : diff;
    *pred = *pred < -32768 ? -32768 : *pred > 32767 ? 32767 : *pred;
    *idx += VADJ[code & 7u];
    *idx = *idx < 0 ? 0 : *idx > 88 ? 88 : *idx;
    return *pred;
}
/* the nearest sample up to p whose decoder state is known (a slice's start too), and that state */
static BRK_COLD uint32_t cp_near(uint32_t p, int32_t *pred, int32_t *idx)
{
    uint32_t c = p / cp_i, k;
    if (c >= VOX_CP)
        c = VOX_CP - 1u;
    *pred = cp_pred[c];
    *idx = cp_idx[c];
    c *= cp_i;
    for (k = v_ns; k-- > 0u; )
        if (v_sl[k] <= p) {
            if (v_sl[k] > c) {
                *pred = v_pred[k];
                *idx = v_idx[k];
                c = v_sl[k];
            }
            break;
        }
    return c;
}
static BRK_COLD void v_state_at(uint32_t p, int32_t *pred, int32_t *idx)   /* the decoder's state before sample p */
{
    uint32_t i;
    for (i = cp_near(p, pred, idx); i < p; i++)
        (void)vdec(pred, idx, i);
}

BRK_COLD void vox_set(const uint8_t *adpcm, uint32_t len, uint32_t rate, const uint32_t *slice, uint32_t nslices, uint32_t bars,
             uint32_t bpm_x100, const uint32_t *steps)
{
    uint32_t k, i, loop, c;
    int32_t pred = 0, idx = 0;
    float e = 0.0f, g;
    v_ok = 0u;                           /* (23 Dec 2026: vd was set for the states below while the render, coming in
                                          * between, still had the old voice's length and slices: noise as a voice was
                                          * changed playing) */
    vd = 0;
    v_gen++;
    if (!adpcm || !len || rate < 4000u || rate > 48000u || !nslices || nslices > VOX_SLICES)   /* (a rate past those:
                                          * no voice of ours, the render's reads a sample without end) */
        return;
    if (bpm_x100 >= 4000u && bpm_x100 <= 40000u && steps && nslices <= 16u) {   /* WASP (22 Dec 2026, DJ Poloch 23:
                                          * "alle Samples auf 2 Takte maximal"): a measured voice two bars at most, a
                                          * longer one (sent before) cut there with its slices past them */
        uint32_t cap = (uint32_t)((float)VOX_MAX_BARS * 16.0f * 1500.0f * (float)rate / (float)bpm_x100);
        if (len > cap)
            len = cap;
        while (nslices > 1u && (steps[nslices - 1u] >= VOX_MAX_BARS * 16u || slice[nslices - 1u] >= len))
            nslices--;
    }
    if (bars > VOX_MAX_BARS)
        bars = VOX_MAX_BARS;
    for (k = 0; k <= nslices; k++)
        v_sl[k] = slice[k] > len ? len : slice[k];
    v_sl[nslices] = len;
    vd = adpcm;                          /* (vdec reads it: the states first, then the voice handed over) */
    cp_i = (len + VOX_CP - 1u) / VOX_CP;
    if (!cp_i)
        cp_i = 1u;
    for (k = 0, i = 0, c = 0; i < len || k < nslices; ) {   /* each slice's decoder state where it begins; every cp_i */
        while (c < VOX_CP && c * cp_i <= i) {
            if (c * cp_i == i) {
                cp_pred[c] = (int16_t)pred;
                cp_idx[c] = (uint8_t)idx;
            }
            c++;
        }
        while (k < nslices && v_sl[k] == i) {
            v_pred[k] = (int16_t)pred;
            v_idx[k] = (uint8_t)idx;
            k++;
        }
        if (i >= len)
            break;
        g = (float)vdec(&pred, &idx, i++) * (1.0f / 32768.0f);
        e += g * g;
    }
    e = e / (float)len * (1.0f / (VOX_LOUD * VOX_LOUD));   /* (its power against the one aimed at) */
    for (g = VOX_GMIN; g < VOX_GMAX && g * g * e < 1.0f; g += 0.05f)
        ;
    v_gain = g;
    for (; c < VOX_CP; c++) {            /* (past the end: the last state) */
        cp_pred[c] = (int16_t)pred;
        cp_idx[c] = (uint8_t)idx;
    }
    vd = 0;
    v_len = len;
    v_rate = rate;
    v_ns = nslices;
    v_bars = bars >= 1u && bars <= 16u ? bars : 2u;   /* (a long voice: up to 16 bars) */
    loop = v_bars * 16u;
    v_bpm = 0.0f;
    if (bpm_x100 >= 4000u && bpm_x100 <= 40000u && steps && nslices <= 16u) {   /* measured: each slice on its 16th */
        uint32_t total = (uint32_t)((float)len * (float)bpm_x100 / (1500.0f * (float)rate) + 0.5f);
        for (k = 0; k < nslices; k++) {
            uint32_t st = steps[k], nx = k + 1u < nslices ? steps[k + 1u] : (total > st ? total : st + 1u);
            if (k && st <= steps[k - 1u])
                break;                   /* (not in order: as a voice of old) */
            v_st[k] = (uint8_t)(st < loop ? st : 255u);   /* (255: past the loop, never on a 16th; loop <= 256) */
            if (st >= loop)
                v_st[k] = 0xFFu;
            v_p16[k] = (uint8_t)(nx > st ? (nx - st > 255u ? 255u : nx - st) : 1u);
        }
        if (k == nslices)
            v_bpm = (float)bpm_x100 * 0.01f;
    }
    vd = adpcm;
    v_gen++;
    v_ok = 1u;
}
float vox_bpm(void) { return v_bpm; }
uint32_t vox_sl(uint32_t k) { return k < v_ns ? v_sl[k] : v_len; }
uint32_t vox_st(uint32_t k) { return v_bpm > 0.0f && k < v_ns ? v_st[k] : 255u; }
BRK_COLD uint32_t vox_move(uint32_t k, int32_t d)
{
    int32_t gap = (int32_t)(v_rate / 100u), p, lo, hi, pred, idx, st;   /* (10 ms, the shortest slice) */
    if (!v_ok || k >= v_ns)
        return 0u;
    lo = k ? (int32_t)v_sl[k - 1u] + gap : 0;
    hi = (int32_t)v_sl[k + 1u] - gap;
    p = (int32_t)v_sl[k] + d;
    p = p > hi ? hi : p < lo ? lo : p;
    if (lo > hi || p == (int32_t)v_sl[k])
        return v_sl[k];
    v_state_at((uint32_t)p, &pred, &idx);
    v_ok = 0u;                           /* (the render, an interrupt: never half of it) */
    v_sl[k] = (uint32_t)p;
    v_pred[k] = (int16_t)pred;
    v_idx[k] = (uint8_t)idx;
    if (v_bpm > 0.0f && k && v_st[k] != 255u) {
        st = (int32_t)((float)p * v_bpm / (15.0f * (float)v_rate) + 0.5f);
        lo = (int32_t)v_st[k - 1u] + 1;
        hi = (int32_t)v_st[k] + v_p16[k] - 1;
        st = st > hi ? hi : st < lo ? lo : st;
        v_p16[k] = (uint8_t)(hi + 1 - st);
        v_p16[k - 1u] = (uint8_t)(st - lo + 1);
        v_st[k] = (uint8_t)st;
    }
    v_ok = 1u;
    return (uint32_t)p;
}

void vox_key(int32_t k, int on)
{
    if (on) {
        q_key = k;
        q_n++;
    } else {
        q_up = k;
        q_up_n++;
    }
}
void vox_stop(void) { v_gen++; }
void vox_lane(const uint8_t *st) { p_ln = st; p_lgen++; }
void vox_rec(int on) { p_rec = (uint8_t)on; }
int vox_rec_get(uint32_t *at, uint32_t *v)
{
    uint32_t r = e_r;
    if (r == e_w)
        return 0;
    *at = e_q[r][0];
    *v = e_q[r][1];
    e_r = (uint8_t)((r + 1u) & 7u);
    return 1;
}
void vox_pat(uint32_t pos) { r_pat = pos; }
static BRK_COLD void e_put(uint32_t at, uint32_t v)
{
    uint32_t w = e_w, n = (w + 1u) & 7u;
    if (n == e_r)
        return;                          /* (full: the main loop held up over seven 16ths) */
    e_q[w][0] = (uint8_t)(at % VOX_LANE);
    e_q[w][1] = (uint8_t)v;
    e_w = (uint8_t)n;
}
static uint32_t ln_at(uint32_t at)
{
    const uint8_t *l = p_ln;
    return l ? (uint32_t)l[at % VOX_LANE * 4u] >> 3 : 0u;
}
BRK_COLD void vox_params(float level, float pitch, uint32_t mode, float gate)
{
    float r = 1.0f, p = pitch < -24.0f ? -24.0f : pitch > 24.0f ? 24.0f : pitch;
    while (p >= 1.0f) { r *= 1.059463094f; p -= 1.0f; }
    while (p <= -1.0f) { r *= 0.943874313f; p += 1.0f; }
    p_lvl = level < 0.0f ? 0.0f : level > 1.0f ? 1.0f : level;
    p_ratio = r;
    p_mode = mode < VOX_MODES ? mode : 0u;
    p_gate = gate < 0.05f ? 0.05f : gate > 1.0f ? 1.0f : gate;
}
void vox_pads(uint32_t mask) { p_pads = mask; }
BRK_COLD void vox_fx(uint32_t slicer, float delay, float filter, float crush)
{
    fx_sl = slicer < 7u ? slicer : 0u;
    fx_dl = brk_clampf(delay, 0.0f, 1.0f);
    fx_fl = brk_clampf(filter, -1.0f, 1.0f);
    fx_cr = brk_clampf(crush, 0.0f, 1.0f);
}
BRK_COLD void vox_filter(uint32_t kind, float amount)
{
    p_vk = kind < VF_N ? kind : 0u;
    p_va = brk_clampf(amount, kind == VF_BODY || kind == VF_CLEAR ? -1.0f : 0.0f, 1.0f);
}
BRK_COLD void vox_padcfg(const brk_padset_t *p, float flt_target, float flt_res, float flt_speed, int half_keep)
{
    static const float RL[BRK_ROLL_DIVS] = {4.0f, 2.0f, 1.0f, 0.5f, 0.25f, 4.0f / 3.0f, 2.0f / 3.0f, 1.0f / 3.0f, 6.0f,
                                            3.0f, 1.5f};   /* (BRK_ROLL_DIV_NAME's, in 16ths) */
    static const float GL[BRK_GATE_DIVS] = {2.0f, 1.0f, 0.5f};
    uint32_t k;
    for (k = 0; k < 3u; k++)
        pc.roll16[k] = RL[p->roll_div[k] < BRK_ROLL_DIVS ? p->roll_div[k] : 1u + k];
    pc.roll_lvl = p->roll_level ? (float)(p->roll_level > 100u ? 100u : p->roll_level) * 0.01f : 1.0f;
    pc.roll_dec = brk_clampf(p->roll_decay, -0.9f, 0.9f);
    pc.frz_sh = (uint8_t)(p->frz_len & 3u);
    pc.frz_pm = brk_exp2f(brk_clampf(p->frz_pitch, -12.0f, 12.0f) * (1.0f / 12.0f));
    pc.half = brk_clampf(p->half_speed, 0.03f, 0.75f);
    pc.stop16 = brk_clampf(p->stop_beats, 0.25f, 16.0f) * 4.0f;
    pc.spin16 = brk_clampf(p->spin_steps, 0.25f, 8.0f);
    pc.gate16 = GL[p->gate_div < BRK_GATE_DIVS ? p->gate_div : 1u];
    pc.gate_len = brk_clampf(p->gate_len, 0.1f, 0.9f);
    pc.rnd_amt = brk_clampf(p->rnd_amount, 0.0f, 1.0f);
    pc.rnd_pit = brk_clampf(p->rnd_pitch, 0.0f, 12.0f);
    pc.flt_t = brk_clampf(flt_target, -1.0f, 1.0f);
    pc.flt_r = brk_clampf(flt_res, 0.0f, 0.95f);
    pc.flt_s = brk_clampf(flt_speed, 0.0f, 1.0f);
    pc.keep = (uint8_t)(half_keep != 0 || p->half_speed < BRK_STRETCH);
}
int32_t vox_slice(void) { return s_slice; }
#ifdef __EMSCRIPTEN__                    /* (the emulator's tests: each slice's start, in samples since boot) */
static uint32_t t_clk, t_off, t_n, t_at[64];
static int32_t t_k[64];
static uint32_t t_st[64], t_cur;
__attribute__((used, visibility("default"))) uint32_t web_vox_trig_step(uint32_t i) { return t_st[i & 63u]; }
__attribute__((used, visibility("default"))) uint32_t web_vox_trig_n(void) { return t_n; }
__attribute__((used, visibility("default"))) uint32_t web_vox_trig_at(uint32_t i) { return t_at[i & 63u]; }
__attribute__((used, visibility("default"))) int32_t web_vox_trig_k(uint32_t i) { return t_k[i & 63u]; }
__attribute__((used, visibility("default"))) float web_vox_gran(void) { return vv[vv_last].on && vv[vv_last].gran ? r_rs / r_rp : 0.0f; }
__attribute__((used, visibility("default"))) uint32_t web_vox_rev(void) { return vv[vv_last].on && vv[vv_last].rev; }
#define T_TRIG(k) (t_at[t_n & 63u] = t_clk + t_off, t_st[t_n & 63u] = t_cur, t_k[t_n++ & 63u] = (k))
#define T_OFF(o) (t_off = (o), t_cur = r_tstep)
#define T_AT(o) (t_off = (o))
#define T_CLK(n) (t_clk += (n), t_off = 0u)
static uint32_t r_tstep;
#else
#define T_TRIG(k) ((void)0)
#define T_OFF(o) ((void)0)
#define T_AT(o) ((void)0)
#define T_CLK(n) ((void)0)
#endif
float vox_pos(void) { return s_pos; }

/* the speeds a voice reads at now: the pitch's (its own pitch on top) and the tempo's; HALF and the tape on both,
 * HALF on the tempo's alone while it keeps the pitch */
static float sp_p(const vv_t *v) { return r_rp * v->pm * r_tape * (pc.keep ? 1.0f : r_half); }
static float sp_s(void) { return r_rs * r_tape * r_half; }

static void v_fade(vv_t *v, uint32_t over)
{
    v->gt = 0.0f;
    v->gd = (v->g > 0.0f ? v->g : 1.0f) / (float)over;
}
/* a head reading from the decoder's state given: its sample before (s0), where between it and the next (fr) */
static void g_begin(vv_t *v, vg_t *h, uint32_t at, int32_t pred, int32_t idx, int32_t s0, float fr, int top, uint32_t left)
{
    h->at = at;
    h->pred = pred;
    h->idx = idx;
    h->s0 = (float)s0 * (1.0f / 32768.0f);
    h->s1 = h->at < v->end ? (float)vdec(&h->pred, &h->idx, h->at++) * (1.0f / 32768.0f) : 0.0f;
    h->fr = fr < 0.0f ? 0.0f : fr >= 1.0f ? 0.999f : fr;
    h->c = top ? -1.0f : 1.0f;
    h->s = 0.0f;
    h->left = left;
    h->on = 1u;
}
static BRK_COLD void v_to_gran(vv_t *v)           /* (WASP) a plain voice on by grains from where it is (HALF keeping the pitch) */
{
    vg_t *h = &v->h[0];
    if (!v->on || v->gran || v->rev || !h->on)
        return;
    v->sat = h->at;
    v->spred = h->pred;
    v->sidx = h->idx;
    v->slast = (int32_t)(h->s1 * 32768.0f);
    v->spos = (float)h->at - 1.0f + h->fr;
    v->hc = 0u;
    h->c = -1.0f;
    h->s = 0.0f;
    h->left = VG_HOP;
    g_begin(v, &v->h[1], h->at, h->pred, h->idx, v->slast, 0.0f, 0, VG_LEN);
    v->gran = 1u;
}
static int v_want_gran(const vv_t *v)    /* (the tempo's speed off the pitch's: stretched by grains) */
{
    float p = sp_p(v), q = p > 0.0f ? sp_s() / p : 1.0f;
    return q > 1.002f || q < 0.998f;
}
/* (WASP, 22 Dec 2026, DJ Poloch 23: "Rev noch an Tempo anpassen") backwards on the tempo: the scout walks back at the
 * tempo's speed, every VG_HOP a grain begins where it is and reads backwards at the pitch's speed under the window (a
 * grain's place in its s0); the first at its window's top */
static BRK_COLD void g_far(const vv_t *v, vg_t *h)   /* the decoder's state where grain h will have read down to */
{
    int32_t lo = (int32_t)(h->s0 - sp_p(v) * (float)h->left) - 4;
    h->at = lo > (int32_t)v->rlo ? (uint32_t)lo : v->rlo;
    v_state_at(h->at, &h->pred, &h->idx);
}
static BRK_COLD void rev_gran_at(vv_t *v, float pos)
{
    v->gran = 1u;
    v->spos = v->rpos = pos;
    v->hc = 0u;
    v->h[0].s0 = pos;
    v->h[0].c = -1.0f;
    v->h[0].s = 0.0f;
    v->h[0].left = VG_HOP;
    v->h[0].on = 1u;
    v->h[1].on = 0u;
    g_far(v, &v->h[0]);
}
static BRK_COLD void v_to_rev(vv_t *v, uint32_t lo)   /* (WASP) backwards from where it is, down to lo */
{
    float pos;
    if (!v->on || v->rev)
        return;
    pos = v->gran ? v->spos : (float)v->h[0].at - 1.0f + v->h[0].fr;
    v->rpos = pos;
    v->rlo = lo;
    v->rev = 1u;
    rev_gran_at(v, pos);
}
static BRK_COLD void v_to_fwd(vv_t *v)            /* (WASP) forwards again from where it is */
{
    int32_t pred, idx;
    uint32_t p;
    if (!v->on || !v->rev)
        return;
    if (v->gran)
        v->rpos = v->spos;
    p = v->rpos <= 0.0f ? 0u : (uint32_t)v->rpos;
    if (p >= v_len) {
        v_fade(v, 64u);
        return;
    }
    v_state_at(p, &pred, &idx);
    v->rev = 0u;
    v->gran = 0u;
    if (v->end <= p)
        v->end = v_len;
    g_begin(v, &v->h[0], p, pred, idx, pred, v->rpos - (float)p, 1, 0xFFFFFFFFu);
    v->h[1].on = 0u;
    if (v_want_gran(v))                  /* (stretched: on by grains from there) */
        v_to_gran(v);
}
/* slice k in the other voice, the last one faded out; for len samples at most (the GATE; -1 open); its level and pitch;
 * plain: read straight, no grains (FREEZE's loop) */
static BRK_COLD void v_trig(int32_t k, int32_t len, float amp, float pm, int plain)
{
    vv_t *o = &vv[vv_last], *v = &vv[vv_last ^ 1u];
    float q;
    if (k < 0 || (uint32_t)k >= v_ns)
        return;
    if (o->on)
        v_fade(o, 96u);
    vv_last ^= 1u;
    v->gen = v_gen;
    v->k = k;
    v->end = (r_pads & (PB(PAD_HALF) | PB(PAD_TAPESTOP))) ? v_len : v_sl[k + 1];
    v->amp = amp;
    v->pm = pm;
    v->f1 = v->f2 = 0.0f;
    v->rev = 0u;
    {
        float p = sp_p(v);
        q = p > 0.0f ? sp_s() / p : 1.0f;
    }
    v->gran = (uint8_t)(!plain && (q > 1.002f || q < 0.998f));   /* (the same speed: read straight, no grains) */
    /* the first grain at its window's top for half a grain (the plain head: no window, its whole) */
    g_begin(v, &v->h[0], v_sl[k], v_pred[k], v_idx[k], 0, 0.0f, 1, v->gran ? VG_HOP : 0xFFFFFFFFu);
    if (v->gran) {
        g_begin(v, &v->h[1], v_sl[k], v_pred[k], v_idx[k], 0, 0.0f, 0, VG_LEN);
        v->sat = v_sl[k];
        v->spred = v_pred[k];
        v->sidx = v_idx[k];
        v->slast = 0;
        v->spos = (float)v_sl[k];
        v->hc = 0u;
    } else
        v->h[1].on = 0u;
    if (r_pads & PB(PAD_REVERSE)) {      /* (WASP: REVERSE held: from the slice's end, backwards) */
        v->rev = 1u;
        v->gran = 0u;
        v->rpos = (float)(v_sl[k + 1] > v_sl[k] + 1u ? v_sl[k + 1] - 1u : v_sl[k]);
        v->rlo = v_sl[k];
        rev_gran_at(v, v->rpos);         /* (on the tempo, by grains) */
    }
    v->g = 0.0f;
    v->gt = 1.0f;
    v->gd = 1.0f / 32.0f;                /* (in over 32 samples: a cut never clicks) */
    v->left = len;
    v->on = 1u;
    s_slice = k;
    r_lastk = k;
    T_TRIG(k);
}
/* the 16ths a slice takes in the loop: a measured voice's own, else its bars' 16ths shared among the slices */
static uint32_t v_per(int32_t k)
{
    uint32_t p;
    if (v_bpm > 0.0f && k >= 0 && (uint32_t)k < v_ns)
        return v_p16[k];
    p = v_bars * 16u / (v_ns ? v_ns : 16u);
    return p ? p : 1u;
}
static float h_read(vv_t *v, vg_t *h, float speed)   /* a head's sample, then moved on by speed */
{
    float y = h->s0 + (h->s1 - h->s0) * h->fr;
    h->fr += speed;
    while (h->fr >= 1.0f) {
        h->fr -= 1.0f;
        h->s0 = h->s1;
        h->s1 = h->at < v->end ? (float)vdec(&h->pred, &h->idx, h->at++) * (1.0f / 32768.0f) : 0.0f;
    }
    return y;
}
/* (WASP) what every sample of a voice goes through on its way out: its gain, the GATE and the tape's, the FILTER.
 * i: its place in the block (n long) */
static float d_send0;
static float cr_q;                       /* (CRUSH: its step, 0 off; the samples each is held) */
static uint32_t cr_n;
static inline void v_out(vv_t *v, float *x, uint32_t i, float y)
{
    float e = r_tg;
    if (cr_q > 0.0f) {                   /* CRUSH: a lower rate, fewer bits */
        if (v->cn == 0u) {
            v->ch = (float)(int32_t)(y / cr_q + (y < 0.0f ? -0.5f : 0.5f)) * cr_q;
            v->cn = cr_n;
        }
        v->cn--;
        y = v->ch;
    }
    if (g_p > 0.0f) {                    /* GATE: open for g_open of each g_p, 1 ms edges */
        float ph = g_ph + (float)i;
        int32_t w = (int32_t)(ph / g_p);
        float a, b;
        ph -= (float)w * g_p;
        a = ph * (1.0f / 44.0f);
        b = (g_open - ph) * (1.0f / 44.0f);
        a = a < b ? a : b;
        e *= a < 0.0f ? 0.0f : a > 1.0f ? 1.0f : a;
    }
    y *= e;
    if (fl_on) {                         /* FILTER: a TPT state-variable, low-pass or high-pass */
        float v3 = y - v->f2, v1 = fa1 * v->f1 + fa2 * v3, v2 = v->f2 + fa2 * v->f1 + fa3 * v3;
        v->f1 = 2.0f * v1 - v->f1;
        v->f2 = 2.0f * v2 - v->f2;
        y = fl_hp ? y - fk * v1 - v2 : v2;
    }
    x[i] += y;
}
/* (WASP) a voice backwards: pieces decoded forwards into the stack, read from their ends */
#define VR_BUF 384u
/* samples lo .. hi - 1 into buf; from the state kept at the grain's far end (h->at), so what lies before the grain is
 * walked once a grain, not once a piece */
static void rev_fill(const vg_t *h, int16_t *buf, int32_t lo, int32_t hi)
{
    int32_t pred = h->pred, idx = h->idx;
    uint32_t j = h->at;
    if ((uint32_t)lo < j)                /* (read faster since) */
        j = cp_near((uint32_t)lo, &pred, &idx);
    for (; j < (uint32_t)hi; j++) {
        int32_t s = vdec(&pred, &idx, j);
        if (j >= (uint32_t)lo)
            buf[j - (uint32_t)lo] = (int16_t)s;
    }
}
#define VRG_M 128u                       /* (backwards by grains: a piece's samples at most) */
static void v_run_rev_gran(vv_t *v, float *x, uint32_t at, uint32_t n, float lvl)
{
    int16_t buf[VR_BUF];
    float acc[VRG_M];
    float rp = sp_p(v), rs = sp_s();
    uint32_t i = 0, j, g;
    if (rp > 2.5f)
        rp = 2.5f;
    if (rp < 1e-4f)
        rp = 1e-4f;
    while (i < n && v->on) {
        uint32_t m = n - i;
        if (m > VRG_M)
            m = VRG_M;
        if (m > VG_HOP - v->hc)          /* (a grain begins only between pieces) */
            m = VG_HOP - v->hc;
        for (j = 0; j < m; j++)
            acc[j] = 0.0f;
        for (g = 0; g < 2u; g++) {       /* each grain: its piece, backwards, windowed */
            vg_t *h = &v->h[g];
            int32_t hi, lo;
            if (!h->on)
                continue;
            hi = (int32_t)h->s0 + 2;
            if (hi > (int32_t)v_len)
                hi = (int32_t)v_len;
            lo = (int32_t)(h->s0 - rp * (float)m) - 2;
            if (lo < (int32_t)v->rlo)
                lo = (int32_t)v->rlo;
            if (hi - lo > (int32_t)VR_BUF)
                lo = hi - (int32_t)VR_BUF;
            if (hi > lo)
                rev_fill(h, buf, lo, hi);
            for (j = 0; j < m && h->on; j++) {
                float p = h->s0, c;
                int32_t ip = (int32_t)p;
                if (hi > lo && p >= (float)v->rlo && ip >= lo && ip + 1 < hi)
                    acc[j] += ((float)buf[ip - lo] + ((float)buf[ip + 1 - lo] - (float)buf[ip - lo]) * (p - (float)ip)) *
                              (1.0f / 32768.0f) * (0.5f - 0.5f * h->c);
                h->s0 -= rp;
                c = h->c;
                h->c = c * VG_COS - h->s * VG_SIN;
                h->s = h->s * VG_COS + c * VG_SIN;
                if (--h->left == 0u)
                    h->on = 0u;
            }
        }
        for (j = 0; j < m; j++, i++) {   /* out, the voice's gain and the rest */
            if (v->g != v->gt) {
                v->g += v->g < v->gt ? v->gd : -v->gd;
                if ((v->gt > 0.0f && v->g > v->gt) || (v->gt <= 0.0f && v->g < 0.0f))
                    v->g = v->gt;
            }
            v->spos -= rs;
            if (v->gt > 0.0f && v->spos < (float)v->rlo + 64.0f * (rs > 1e-4f ? rs : 1e-4f))
                v_fade(v, 64u);
            v_out(v, x, at + i, acc[j] * v->g * lvl * v->amp);
            if (v->left > 0 && --v->left == 0 && v->gt > 0.0f)
                v_fade(v, 220u);
            if (v->g <= 0.0f && v->gt <= 0.0f) {
                v->on = 0u;
                return;
            }
        }
        v->rpos = v->spos;
        v->hc += m;
        if (v->hc >= VG_HOP) {           /* a grain from where the scout is */
            vg_t *h = v->h[0].on ? &v->h[1] : &v->h[0];
            v->hc = 0u;
            if (v->spos > (float)v->rlo) {
                h->s0 = v->spos;
                h->c = 1.0f;
                h->s = 0.0f;
                h->left = VG_LEN;
                h->on = 1u;
                g_far(v, h);
            }
        }
    }
}
static void v_run(vv_t *v, float *x, uint32_t at, uint32_t n, float lvl)
{
    uint32_t i, j;
    float rp, rs;
    if (!v->on)
        return;
    if (v->rev) {
        v_run_rev_gran(v, x, at, n, lvl);   /* (by grains always: the same speeds, the whole read again) */
        return;
    }
    rp = sp_p(v);
    rs = sp_s();
    for (i = 0; i < n; i++) {
        float y;
        if (v->g != v->gt) {
            v->g += v->g < v->gt ? v->gd : -v->gd;
            if ((v->gt > 0.0f && v->g > v->gt) || (v->gt <= 0.0f && v->g < 0.0f))
                v->g = v->gt;
        }
        if (!v->gran) {
            vg_t *h = &v->h[0];
            y = h_read(v, h, rp);
            if (h->at >= v->end && h->fr + rp >= 1.0f && v->gt > 0.0f)
                v_fade(v, 32u);
            if (v->end - h->at < 64u && v->gt > 0.0f)   /* (out over its last 64) */
                v_fade(v, 64u);
        } else {
            y = 0.0f;
            for (j = 0; j < 2u; j++) {
                vg_t *h = &v->h[j];
                float c;
                if (!h->on)
                    continue;
                y += h_read(v, h, rp) * (0.5f - 0.5f * h->c);
                c = h->c;
                h->c = c * VG_COS - h->s * VG_SIN;
                h->s = h->s * VG_COS + c * VG_SIN;
                if (--h->left == 0u)
                    h->on = 0u;
            }
            v->spos += rs;               /* the scout to where the slice is at the tempo */
            while (v->sat < v->end && (float)v->sat < v->spos)
                v->slast = vdec(&v->spred, &v->sidx, v->sat++);
            if (++v->hc >= VG_HOP) {     /* a grain from there */
                vg_t *h = v->h[0].on ? &v->h[1] : &v->h[0];
                v->hc = 0u;
                if (v->sat < v->end)
                    g_begin(v, h, v->sat, v->spred, v->sidx, v->slast, v->spos - (float)v->sat + 1.0f, 0, VG_LEN);
            }
            if (v->gt > 0.0f && ((float)v->end - v->spos) < 64.0f * (rs > 1e-4f ? rs : 1e-4f))   /* (out over its
                                          * last 64 at the tempo) */
                v_fade(v, 64u);
        }
        v_out(v, x, at + i, y * v->g * lvl * v->amp);
        if (v->left > 0 && --v->left == 0 && v->gt > 0.0f)   /* (the GATE closes: out over 5 ms) */
            v_fade(v, 220u);
        if (v->g <= 0.0f && v->gt <= 0.0f) {
            v->on = 0u;
            return;
        }
    }
}
static void v_mix(float *x, uint32_t at, uint32_t n)
{
    float lvl = v_gain * p_lvl * p_lvl;
    if (!n)
        return;
    v_run(&vv[0], x, at, n, lvl);
    v_run(&vv[1], x, at, n, lvl);
}
/* WASP (26 Dec 2026, DJ Poloch 23): SCRATCH on the voice (brk.h): a slice under the hand, the sequence running on silent
 * under it; a piece at a time, decoded forwards into the stack, whichever way the hand goes. sc_at, sc_pr, sc_ix: the
 * decoder's state kept where the next piece can begin (going back: 256 samples before this one) */
#define SC_M 64u
#define SC_BUF 320
static uint32_t sc_m, sc_was, sc_at;
static int32_t sc_k = -1, sc_nx, sc_pr, sc_ix;
static float sc_amp;
static brk_scr_t sc_s;
static vv_t sc_v;                        /* (its FILTER's and CRUSH's state) */
static __attribute__((noinline)) BRK_COLD void scr_run(float *x, uint32_t n, float pos16, float steplen)
{
    int16_t buf[SC_BUF];
    float ps[SC_M], gn[SC_M], l, lvl = v_gain * p_lvl * p_lvl, d = sc_m ? 1.0f / 96.0f : -1.0f / 96.0f, at = 0.0f;
    uint32_t i = 0, j, m;
    if (sc_m && !sc_was) {
        sc_nx = r_key >= 0 ? r_key : r_lastk >= 0 ? r_lastk : 0;
        sc_k = -1;
    }
    if (sc_m)
        brk_scr_block(&sc_s, sc_m, pos16, steplen, !sc_was);
    sc_was = sc_m;
    m = sc_m ? sc_m : 8u;                /* (let go: out over its last 96 samples) */
    l = 0.5f * BRK_SCR_16[(m >> 4) % BRK_SCR_RATES] * steplen * r_rp;
    if (sc_k >= (int32_t)v_ns)
        sc_k = -1;
    while (i < n) {
        uint32_t c = n - i < SC_M ? n - i : SC_M;
        int32_t lo, hi, w, pr, ix;
        for (j = 0; j < c; j++) {
            float g;
            at = brk_scr_tick(&sc_s, m, &g);
            if (sc_k != sc_nx) {         /* (another slice: the fader shut first) */
                g = 0.0f;
                if (sc_s.g < 0.02f) {
                    sc_k = sc_nx = (uint32_t)sc_nx < v_ns ? sc_nx : 0;
                    sc_at = 0xFFFFFFFFu;
                }
            }
            sc_s.g += (g - sc_s.g) * 0.03f;
            gn[j] = sc_s.g;
            ps[j] = brk_clampf((float)v_sl[sc_k < 0 ? 0 : sc_k] + (at - 0.12f) * l, 0.0f, (float)v_len - 1.0f);
        }
        w = ps[c - 1u] >= ps[0];         /* (forwards) */
        lo = (int32_t)(w ? ps[0] : ps[c - 1u]);
        hi = (int32_t)(w ? ps[c - 1u] : ps[0]);
        for (j = 1; j < c; j++) {        /* (a turn, or another slice, in it) */
            int32_t p = (int32_t)ps[j];
            lo = p < lo ? p : lo;
            hi = p > hi ? p : hi;
        }
        hi += 2;
        hi = hi > (int32_t)v_len ? (int32_t)v_len : hi;
        hi = hi > lo + SC_BUF ? lo + SC_BUF : hi;
        w = w ? lo : lo - 256;
        j = cp_near((uint32_t)lo, &pr, &ix);
        if (sc_at <= (uint32_t)lo && sc_at > j) {
            j = sc_at;
            pr = sc_pr;
            ix = sc_ix;
        }
        for (; (int32_t)j < hi; j++) {
            if ((int32_t)j == w) {
                sc_at = j;
                sc_pr = pr;
                sc_ix = ix;
            }
            {
                int32_t s = vdec(&pr, &ix, j);
                if ((int32_t)j >= lo)
                    buf[(int32_t)j - lo] = (int16_t)s;
            }
        }
        for (j = 0; j < c; j++, i++) {
            int32_t p = (int32_t)ps[j], q = p + 1 < hi ? p + 1 : p;
            float y = 0.0f;
            sc_amp = brk_clampf(sc_amp + d, 0.0f, 1.0f);
            if (p < hi)
                y = (float)buf[p - lo] + (float)(buf[q - lo] - buf[p - lo]) * (ps[j] - (float)p);
            x[i] *= 1.0f - sc_amp;
            v_out(&sc_v, x, i, y * (1.0f / 32768.0f) * gn[j] * sc_amp * lvl);
        }
    }
    brk_scr_pos = at;
    s_slice = sc_k;
}
static int32_t gate_of(int32_t k, float steplen)
{
    return p_gate >= 0.999f ? -1 : (int32_t)(p_gate * (float)v_per(k) * steplen);
}
static BRK_COLD void roll_hit(float steplen)      /* (WASP) the roll's next repeat */
{
    float amp = 1.0f, len = pc.roll16[r_roll] * steplen;
    uint32_t k;
    if (r_rn) {                          /* (its repeats: their level, quieter each (DECAY > 0) or swelling up to full) */
        float f = pc.roll_dec >= 0.0f ? 1.0f - pc.roll_dec : 1.0f - pc.roll_dec;
        amp = pc.roll_lvl;
        for (k = 1; k < r_rn && k < 64u && amp > 1e-3f && amp < 1.0f; k++)
            amp *= f;
        amp = amp > 1.0f ? 1.0f : amp;
    }
    v_trig(r_rk, (int32_t)len, amp, 1.0f, 0);
    r_rn++;
    r_rnext = (int32_t)len;
    if (r_rnext < 32)
        r_rnext = 32;
}
static BRK_COLD void frz_turn(void)               /* (WASP) FREEZE's loop again */
{
    uint32_t seg = (v_sl[f_k + 1] - v_sl[f_k]) >> pc.frz_sh;
    float sp = r_rp * pc.frz_pm * r_tape * (pc.keep ? 1.0f : r_half);
    if (seg < 64u)
        seg = 64u;
    f_next = (int32_t)((float)seg / (sp > 1e-3f ? sp : 1e-3f));
    if (f_next < 64)
        f_next = 64;
    v_trig(f_k, f_next, 1.0f, pc.frz_pm, 1);
}
/* a 16th begins: a roll, FREEZE; the key held (from its first 16th, again each slice's length), else CHOP's sequence */
static BRK_COLD void v_step(uint32_t step, float steplen)
{
    uint32_t loop = v_bars * 16u, ev = ln_at(r_pat);
    int32_t gl;
    int up = 0;
    if (r_lgen != p_lgen) {
        r_lgen = p_lgen;
        r_lkey = -1;
    }
    if (ev == VOX_OFF) {                 /* (WASP: the lane's key let go) */
        up = r_lkey >= 0;
        r_lkey = -1;
    } else if (ev && ev <= v_ns) {
        r_lkey = (int32_t)ev - 1;
        r_lst = step;
    }
    if (r_roll >= 0) {                   /* (WASP: a roll: it starts on this 16th) */
        if (r_rnext < 0)
            r_rnext = 0;
        return;
    }
    if (f_k >= 0 || (r_pads & PADS_HOLD))   /* (FREEZE, HALF, the tape: what plays runs on) */
        return;
    if (r_pend >= 0) {                   /* (a key pressed: in now) */
        r_key = r_pend;
        r_pend = -1;
        r_kst = step;
        v_trig(r_key, gate_of(r_key, steplen), 1.0f, 1.0f, 0);
        if (p_rec) {
            r_lkey = -1;
            r_rkey = !r_tap;
            e_put(r_pat, (uint32_t)r_key + 1u);
            if (r_tap) {                 /* (a tap: let go at its slice's end, CHOP's sequence back on the next 16th;
                                          * unless the lane has something before that) */
                uint32_t d = 1u, n = p_mode == VOX_CHOP ? 1u : v_per(r_key);
                while (d < n && !ln_at(r_pat + d))
                    d++;
                if (n < VOX_LANE && !ln_at(r_pat + d))
                    e_put(r_pat + d, VOX_OFF);
            }
        }
        if (r_tap)
            r_key = -1;
        r_seq = 0xFFFFFFFFu;
        return;
    }
    if (r_key >= 0) {
        if (r_rkey && step - r_kst < VOX_LANE) {   /* (held while recording: over what the lane had) */
            r_lkey = -1;
            if (ev)
                e_put(r_pat, 0u);
        }
        if ((step - r_kst) % v_per(r_key) == 0u)
            v_trig(r_key, gate_of(r_key, steplen), 1.0f, 1.0f, 0);
        return;
    }
    if (r_lkey >= 0) {                   /* (WASP: the lane's key, as one held) */
        if ((step - r_lst) % v_per(r_lkey) == 0u)
            v_trig(r_lkey, gate_of(r_lkey, steplen), 1.0f, 1.0f, 0);
        r_seq = 0xFFFFFFFFu;
        return;
    }
    if (p_mode != VOX_CHOP) {
        if (up && vv[vv_last].on)
            v_fade(&vv[vv_last], 220u);
        return;
    }
    {
        int32_t k = -1;
        if (v_bpm > 0.0f) {              /* (measured: the slice whose own 16th this is) */
            uint32_t pos = step % loop, j;
            for (j = 0; j < v_ns; j++)
                if (v_st[j] == pos) {
                    k = (int32_t)j;
                    break;
                }
            gl = k >= 0 ? gate_of(k, steplen) : -1;
        } else {                         /* (the slice whose 16ths these are: in as it starts) */
            uint32_t per = v_per(-1), pos = step % loop, kk = pos / per;
            gl = p_gate >= 0.999f ? -1 : (int32_t)(p_gate * (float)per * steplen);
            if (pos % per == 0u && kk < v_ns && kk != r_seq) {
                k = (int32_t)kk;
                r_seq = kk;
            } else if (pos % per)
                r_seq = 0xFFFFFFFFu;
        }
        if (k < 0)
            return;
        if ((r_pads & PB(PAD_RANDOM)) && brk_randf(&r_rng) < pc.rnd_amt) {   /* (WASP: RANDOM: another slice, another
                                          * pitch, now and then) */
            float pm = brk_exp2f((brk_randf(&r_rng) * 2.0f - 1.0f) * pc.rnd_pit * (1.0f / 12.0f));
            v_trig((int32_t)(brk_rand(&r_rng) % v_ns), gl, 1.0f, pm, 0);
            return;
        }
        v_trig(k, gl, 1.0f, 1.0f, 0);
    }
}
static BRK_COLD void pads_edges(int sync, float steplen)   /* (WASP) the black keys pressed and let go since the last block */
{
    uint32_t now = p_pads, on, off, p;
    vv_t *v = &vv[vv_last];
    sc_m = (now & PB(PAD_TAPESTOP)) ? brk_scratch_mode() : 0u;
    if (sc_m)                            /* (SCRATCH: no tape stop, all runs on under it) */
        now &= ~PB(PAD_TAPESTOP);
    on = now & ~r_pads;
    off = r_pads & ~now;
    r_pads = now;
    for (p = 0; p < 3u; p++)             /* a roll pressed: it rolls (the last pressed), the slice sounding */
        if (on & PB(p)) {
            r_roll = (int32_t)p;
            r_rk = r_key >= 0 ? r_key : r_lastk >= 0 ? r_lastk : 0;
            r_rn = 0u;
            r_rnext = sync ? -1 : 0;
        }
    if (r_roll >= 0 && off & PB(r_roll)) {   /* let go: another roll still held goes on, else the sequence back */
        int32_t q = -1;
        for (p = 3u; p-- > 0u;)
            if (now & PB(p)) {
                q = (int32_t)p;
                break;
            }
        r_roll = q;
        if (q < 0)
            r_seq = 0xFFFFFFFFu;
    }
    if (on & PB(PAD_FREEZE) && v_ns && r_lastk >= 0) {   /* FREEZE: the slice sounding (or last heard) loops */
        f_k = r_lastk >= 0 ? r_lastk : 0;
        frz_turn();
    }
    if (off & PB(PAD_FREEZE)) {
        f_k = -1;
        r_seq = 0xFFFFFFFFu;
    }
    if (on & (PB(PAD_HALF) | PB(PAD_TAPESTOP)) && v->on) {   /* HALF, the tape: what plays runs on */
        if (v->rev)
            v->rlo = 0u;
        else
            v->end = v_len;
        v->left = -1;
    }
    if (off & (PB(PAD_HALF) | PB(PAD_TAPESTOP)))
        r_seq = 0xFFFFFFFFu;
    if (on & PB(PAD_REVERSE))            /* REVERSE: the voice playing backwards from where it is */
        v_to_rev(v, (r_pads & (PB(PAD_HALF) | PB(PAD_TAPESTOP))) ? 0u : v_sl[v->k]);
    if (off & PB(PAD_REVERSE))
        v_to_fwd(v);
    (void)steplen;
}

/* section i: at hz, k its damping (1 / Q), what of the input, its band-pass and its low-pass goes out */
static BRK_COLD void vf_sec(uint32_t i, float hz, float k, float m0, float m1, float m2)
{
    float g = brk_tan_pi_c(hz / (float)BRK_SR);
    vf_s[i].a1 = 1.0f / (1.0f + g * (g + k));
    vf_s[i].a2 = g * vf_s[i].a1;
    vf_s[i].a3 = g * vf_s[i].a2;
    vf_s[i].m0 = m0;
    vf_s[i].m1 = m1;
    vf_s[i].m2 = m2;
}
static BRK_COLD void vf_hp(uint32_t i, float hz, float k) { vf_sec(i, hz, k, 1.0f, -k, -1.0f); }
static BRK_COLD void vf_bell(uint32_t i, float hz, float q, float db)
{
    float A = brk_exp2f(db * 0.0830482f), k = 1.0f / (q * A);   /* (10^(db / 40)) */
    vf_sec(i, hz, k, 1.0f, k * (A * A - 1.0f), 0.0f);
}
static BRK_COLD void vf_set(void)        /* the kind's sections for how much it is on */
{
    static const float VW[5][3] = {{730.0f, 1090.0f, 2440.0f}, {530.0f, 1840.0f, 2480.0f}, {270.0f, 2290.0f, 3010.0f},
                                   {570.0f, 840.0f, 2410.0f}, {300.0f, 870.0f, 2240.0f}};   /* (A E I O U: a man's
                                          * first three formants, Peterson and Barney 1952) */
    static const float VG[3] = {1.0f, 0.8f, 0.5f}, VK[3] = {0.22f, 0.14f, 0.12f};
    float a = vf_a, p;
    uint32_t i, j;
    vf_n = 2u;
    switch (vf_k) {
    case VF_LOWCUT:
        p = 60.0f * brk_exp2f(a * 3.06f);
        vf_hp(0u, p, 1.848f);
        vf_hp(1u, p, 0.765f);
        break;
    case VF_BODY:
        vf_n = 1u;
        vf_bell(0u, 250.0f, 0.8f, (a > 0.0f ? 9.0f : 12.0f) * a);
        break;
    case VF_CLEAR:
        vf_n = 1u;
        vf_bell(0u, 3500.0f, 0.7f, (a > 0.0f ? 9.0f : 12.0f) * a);
        break;
    case VF_DEESS:
        vf_n = 1u;
        vf_sec(0u, 5500.0f, 1.414f, 1.0f, 0.0f, -1.0f);   /* (all but the low-pass: taken off, no bump under it) */
        break;
    case VF_PHONE:
        vf_n = 3u;
        p = 100.0f * brk_exp2f(a * 2.64f);
        vf_hp(0u, p, 1.848f);
        vf_hp(1u, p, 0.765f);
        vf_sec(2u, 9000.0f * brk_exp2f(-a * 2.34f), 0.9f, 0.0f, 0.0f, 1.0f);
        break;
    case VF_MEGA:
        vf_n = 3u;
        vf_hp(0u, 300.0f * brk_exp2f(a), 1.2f);
        vf_bell(1u, 1700.0f, 1.2f, 4.0f + 10.0f * a);
        vf_sec(2u, 5000.0f - 1800.0f * a, 0.8f, 0.0f, 0.0f, 1.0f);
        vf_drv = 1.0f + 7.0f * a;
        vf_out = 0.75f - 0.3f * a;
        break;
    case VF_VOWEL:
        vf_n = 3u;
        p = a * 4.0f;
        j = p >= 3.999f ? 3u : (uint32_t)p;
        p -= (float)j;
        for (i = 0; i < 3u; i++)         /* (side by side: each its band alone) */
            vf_sec(i, VW[j][i] + (VW[j + 1u][i] - VW[j][i]) * p, VK[i], 0.0f, VK[i] * VG[i] * 2.2f, 0.0f);
        break;
    default:
        vf_n = 0u;
        break;
    }
}
/* the voice's block b (n samples) through it: dry into wet over a block as it comes on, back as it goes or changes */
static __attribute__((noinline)) void vf_run(float *b, uint32_t n)
{
    float to = p_vk == vf_k && p_va != 0.0f ? 1.0f : 0.0f, w = vf_wet, dw = (to - w) / (float)n, lv;
    float a = p_vk == vf_k && p_va != 0.0f ? p_va : vf_a, cut = 1.6f * vf_a;
    uint32_t i, j;
    vf_a += (a - vf_a) * 0.2f;
    if (vf_a - a < 0.002f && a - vf_a < 0.002f)
        vf_a = a;
    if (vf_a != vf_was) {
        vf_set();
        vf_was = vf_a;
    }
    lv = v_gain * p_lvl * p_lvl;
    lv = lv > 0.05f ? lv : 0.05f;  /* (the drive the same whatever VOICE's LEVEL) */
    VF_ROLLED
    for (i = 0; i < n; i++) {
        float in = b[i], y = in, sum = 0.12f * in, v1 = 0.0f, v2, v3;
        VF_ROLLED
        for (j = 0; j < vf_n; j++) {
            float s = vf_k == VF_VOWEL ? in : y;
            v3 = s - vf_s[j].s2;
            v1 = vf_s[j].a1 * vf_s[j].s1 + vf_s[j].a2 * v3;
            v2 = vf_s[j].s2 + vf_s[j].a2 * vf_s[j].s1 + vf_s[j].a3 * v3;
            vf_s[j].s1 = 2.0f * v1 - vf_s[j].s1;
            vf_s[j].s2 = 2.0f * v2 - vf_s[j].s2;
            y = vf_s[j].m0 * s + vf_s[j].m1 * v1 + vf_s[j].m2 * v2;
            sum += y;
            if (vf_k == VF_MEGA && j == 1u) {   /* driven, before its top comes off */
                y *= vf_drv / lv;
                y = y / (1.0f + (y < 0.0f ? -y : y)) * lv * vf_out;
            }
        }
        if (vf_k == VF_VOWEL)
            y = sum;
        else if (vf_k == VF_DEESS) {     /* y: over 5.5 kHz; down by how far the highs stand out of the whole */
            float hp = y - 1.414f * v1, h = hp < 0.0f ? -hp : hp, f = in < 0.0f ? -in : in, g;
            vf_eh += (h - vf_eh) * (h > vf_eh ? 0.02f : 0.0008f);
            vf_ef += (f - vf_ef) * (f > vf_ef ? 0.02f : 0.0008f);
            g = vf_ef > 1e-4f ? (vf_eh / vf_ef - 0.2f) * 2.5f : 0.0f;
            g = (g < 0.0f ? 0.0f : g > 1.0f ? 1.0f : g) * cut;
            y = in - y * (g > 0.95f ? 0.95f : g);
        }
        w += dw;
        b[i] = in + (y - in) * w;
    }
    vf_wet = to;
    VF_ROLLED
    for (j = 0; j < 3u; j++) {           /* (silence: their last down to nothing, not on for ever as denormals) */
        if (vf_s[j].s1 < 1e-9f && vf_s[j].s1 > -1e-9f)
            vf_s[j].s1 = 0.0f;
        if (vf_s[j].s2 < 1e-9f && vf_s[j].s2 > -1e-9f)
            vf_s[j].s2 = 0.0f;
    }
}

static BRK_COLD void vox_play(float *x, uint32_t n, int playing, uint32_t step, float phase16, float steplen);
void vox_render(float *x, float *echo, float *b, uint32_t n, int playing, uint32_t step, float phase16, float steplen)
{
    uint32_t i;
    float e, de;
    if (vf_wet <= 0.0f && vf_k != p_vk) {   /* another kind (the last one gone): from silence */
        vf_k = p_vk;
        vf_a = p_va;
        vf_was = -9.0f;
        vf_eh = vf_ef = 0.0f;
        VF_ROLLED
        for (i = 0; i < 3u; i++)
            vf_s[i].s1 = vf_s[i].s2 = 0.0f;
    }
    VF_ROLLED
    for (i = 0; i < n; i++)
        b[i] = 0.0f;
    vox_play(b, n, playing, step, phase16, steplen);   /* (the voice alone, then its FILTER, the DELAY after it) */
    if (vf_k && (vf_wet > 0.0f || p_va != 0.0f))
        vf_run(b, n);
    e = d_send0;
    de = (d_send - d_send0) / (float)n;
    VF_ROLLED
    for (i = 0; i < n; i++, e += de) {
        float y = b[i], a = brk_absf(y);
        if (a > VOX_KNEE) {
            a = (a - VOX_KNEE) * (1.0f / (1.0f - VOX_KNEE));
            a = VOX_KNEE + (1.0f - VOX_KNEE) * a / (1.0f + a);
            y = y < 0.0f ? -a : a;
        }
        x[i] += y;
        echo[i] += y * e;
    }
}
static BRK_COLD void vox_play(float *x, uint32_t n, int playing, uint32_t step, float phase16, float steplen)
{
    uint32_t j, off = n, i;
    int sync = playing && (p_mode != VOX_FREE || p_rec || p_ln);
    static uint32_t r_raw = 0xFFFFFFFFu, r_wrap;
    if (playing) {                       /* (the engine counts PLAY's 16ths in 16 bits: on past 65535, ~1 h 30) */
        if (r_raw != 0xFFFFFFFFu && r_raw >= 65000u && step < 500u)
            r_wrap += 65536u;
        r_raw = step;
        step += r_wrap;
    } else {
        r_raw = 0xFFFFFFFFu;
        r_wrap = 0u;
    }
    if (!v_ok) {
        s_slice = -1;
        sc_amp = 0.0f;
        sc_was = 0u;
        r_roll = f_k = -1;               /* (a roll, FREEZE: the slice they had is gone) */
        r_pads = p_pads;
        return;
    }
    {                                    /* the speeds: the pitch's; the tempo's (the track's BPM to the voice's own) */
        float base = (float)v_rate / (float)BRK_SR;
        r_rp = base * p_ratio;
        r_rs = v_bpm > 0.0f && steplen > 1.0f ? base * ((float)BRK_SR * 15.0f / steplen) / v_bpm : r_rp;
        if (r_rs > 4.0f * base)          /* (a voice 4 times off its tempo: no further) */
            r_rs = 4.0f * base;
        if (r_rs < 0.25f * base)
            r_rs = 0.25f * base;
    }
    for (j = 0; j < 2u; j++)             /* (another voice set, or stopped: before anything reads on from where they were) */
        if (vv[j].gen != v_gen)
            vv[j].on = 0u;
    pads_edges(sync, steplen);
    {                                    /* (WASP) HALF, the tape, GATE, FILTER, DUB: their state for this block */
        float sl = steplen > 1.0f ? steplen : 1.0f, ht = (r_pads & PB(PAD_HALF)) ? pc.half : 1.0f, t;
        r_half += (ht - r_half) * 0.3f;
        if (r_half > 0.999f)
            r_half = 1.0f;
        if (r_pads & PB(PAD_TAPESTOP)) { /* the tape: down to nothing over its stop, back over its spin */
            r_tape -= (float)n / (pc.stop16 * sl);
            if (r_tape < 0.0f)
                r_tape = 0.0f;
        } else if (r_tape < 1.0f) {
            r_tape += (float)n / (pc.spin16 * sl);
            if (r_tape > 1.0f)
                r_tape = 1.0f;
        }
        r_tg = r_tape < 0.2f ? r_tape * 5.0f : 1.0f;
        if (r_half < 0.999f && pc.keep)  /* (HALF keeping the pitch: the voice playing on by grains) */
            v_to_gran(&vv[vv_last]);
        if ((r_pads & PB(PAD_GATE)) || fx_sl) {   /* (GATE held, else VOICE FX's SLICER: half of each open) */
            static const float SL16[7] = {0.0f, 4.0f, 2.0f, 1.0f, 0.5f, 4.0f / 3.0f, 2.0f / 3.0f};
            float pos16;
            int pad = (r_pads & PB(PAD_GATE)) != 0u;
            g_p = (pad ? pc.gate16 : SL16[fx_sl]) * sl;
            g_open = (pad ? pc.gate_len : 0.5f) * g_p;
            if (playing)
                pos16 = (float)(step % 64u) + phase16 - (float)n / sl;
            else
                pos16 = (float)(r_free % (uint32_t)(64.0f * sl)) / sl;
            while (pos16 < 0.0f)
                pos16 += 64.0f;
            g_ph = pos16 * sl;
            g_ph -= (float)(int32_t)(g_ph / g_p) * g_p;
        } else
            g_p = 0.0f;
        r_free += n;
        t = (r_pads & PB(PAD_FILTER)) ? pc.flt_t : fx_fl;   /* (the pad's throw, else VOICE FX's FILTER) */
        fl_s += (t - fl_s) * ((r_pads & PB(PAD_FILTER)) ? 0.01f + 0.3f * pc.flt_s : 0.07f);
        fl_on = (uint8_t)(fl_s < -0.01f || fl_s > 0.01f);
        if (fl_on) {
            float a = brk_clampf(fl_s < 0.0f ? -fl_s : fl_s, 0.0f, 1.0f), hz, g;
            fl_hp = (uint8_t)(fl_s > 0.0f);
            hz = fl_hp ? 20.0f * brk_exp2f(a * 8.2f) : 18000.0f * brk_exp2f(-a * 7.8f);
            g = brk_tan_pi_c(hz / (float)BRK_SR);
            fk = 2.0f - 2.0f * ((r_pads & PB(PAD_FILTER)) ? pc.flt_r : 0.35f);
            fa1 = 1.0f / (1.0f + g * (g + fk));
            fa2 = g * fa1;
            fa3 = g * fa2;
        } else
            vv[0].f1 = vv[0].f2 = vv[1].f1 = vv[1].f2 = 0.0f;
        d_send0 = d_send;
        t = (r_pads & PB(PAD_DUB)) ? 1.0f : fx_dl;   /* (DUB held, else VOICE FX's DELAY) */
        d_send += (t - d_send) * 0.3f;
        if (d_send < 1e-3f && t <= 0.0f)
            d_send = 0.0f;
        cr_q = fx_cr > 0.005f ? brk_exp2f(-15.0f + 12.0f * fx_cr) : 0.0f;   /* (CRUSH: 15 bits down to 3, */
        cr_n = 1u + (uint32_t)(fx_cr * 15.0f);   /* each sample held up to 16) */
    }
    if (!sync)
        r_pend = -1;                     /* (stopped before its 16th came: not kept for the next PLAY) */
    if (r_n != q_n) {                    /* a press: on the next 16th (playing), else at once */
        r_n = q_n;
        if (q_key >= 0 && (uint32_t)q_key < v_ns) {
            sc_nx = q_key;               /* (SCRATCH: that slice under the hand) */
            if (sync)
                r_pend = q_key, r_tap = 0u;
            else {
                r_key = q_key;
                r_kst = step;
                if (r_roll >= 0)         /* (WASP: a roll on: it rolls that slice) */
                    r_rk = q_key;
                else if (f_k < 0)
                    v_trig(q_key, -1, 1.0f, 1.0f, 0);
            }
        }
    }
    if (r_up_n != q_up_n) {              /* a release: the sequence back (KEYS: the voice out) */
        r_up_n = q_up_n;
        if (q_up == r_pend)
            r_tap = 1u;
        if (q_up == r_key) {
            if (r_rkey && step - r_kst < VOX_LANE - 1u)   /* (its release: on the next 16th) */
                e_put(r_pat + (step == r_step), VOX_OFF);
            r_rkey = 0u;
            r_key = -1;
            if (sync && p_mode != VOX_CHOP && r_roll < 0 && f_k < 0)
                for (j = 0; j < 2u; j++)
                    if (vv[j].on)
                        v_fade(&vv[j], 220u);
        }
    }
    if (r_roll >= 0 && r_rnext < 0 && !sync)   /* (stopped while waiting for the 16th: at once) */
        r_rnext = 0;
    if (r_roll >= 0 && r_pend >= 0) {    /* (WASP: a key pressed while rolling: the roll takes its slice) */
        r_rk = r_pend;
        r_key = r_tap ? -1 : r_pend;
        r_kst = step;
        r_pend = -1;
    }
    if (!playing && r_play) {            /* (stopped: the sequence's voice out, as the break's) */
        for (j = 0; j < 2u; j++)
            if (vv[j].on && p_mode == VOX_CHOP && r_key < 0 && r_roll < 0 && f_k < 0)
                v_fade(&vv[j], 220u);
        r_seq = 0xFFFFFFFFu;
        r_lkey = -1;
        if (r_rkey)                      /* (stopped with a key held: written as let go) */
            e_put(r_pat + 1u, VOX_OFF);
        r_rkey = 0u;
    }
    r_play = playing;
    if (sync && step != r_step) {        /* a 16th began in this block: where (from how far into it the block ends) */
        float back = phase16 * steplen;
        off = back >= (float)n ? 0u : n - (uint32_t)back;
        if (off >= n)
            off = n - 1u;
    }
    for (i = 0; i < n;) {                /* the block in pieces, at its events: the 16th, a roll's repeat, FREEZE's loop */
        uint32_t e = n;
        if (off < n && off >= i)
            e = off;
        if (r_roll >= 0 && r_rnext >= 0 && i + (uint32_t)r_rnext < e)
            e = i + (uint32_t)r_rnext;
        if (f_k >= 0 && r_roll < 0 && i + (uint32_t)f_next < e)
            e = i + (uint32_t)f_next;
        v_mix(x, i, e - i);
        if (r_roll >= 0 && r_rnext >= 0)
            r_rnext -= (int32_t)(e - i);
        if (f_k >= 0)
            f_next -= (int32_t)(e - i);
        i = e;
        if (i == off && off < n) {
#ifdef __EMSCRIPTEN__
            r_tstep = step;
#endif
            T_OFF(off);
            v_step(step, steplen);
            off = n;                     /* (done) */
        }
        T_AT(i);
        if (r_roll >= 0 && r_rnext == 0)
            roll_hit(steplen);
        else if (f_k >= 0 && r_roll < 0 && f_next <= 0)
            frz_turn();
        if (i >= n)
            break;
    }
    r_step = sync ? step : 0xFFFFFFFFu;
    T_CLK(n);
    {
        vv_t *v = &vv[vv_last];
        if (v->on) {
            s_slice = v->k;
            s_pos = v->rev ? v->rpos : v->gran ? v->spos : (float)v->h[0].at;
        } else if (!vv[vv_last ^ 1u].on)
            s_slice = -1;
    }
    if (sc_m || sc_amp > 0.0f) {
        float p16 = (float)(step & 15u) + phase16 - (float)n / steplen;
        scr_run(x, n, !playing ? -1.0f : p16 < 0.0f ? p16 + 16.0f : p16, steplen);
    }
}

BRK_COLD uint32_t vox_peaks(int8_t *lo, int8_t *hi, uint32_t cols)
{
    uint32_t c, i = 0;
    int32_t pred = 0, idx = 0;
    if (!vd || !v_len || !cols)
        return 0u;
    for (c = 0; c < cols; c++) {
        uint32_t e = v_len / cols * (c + 1u) + v_len % cols * (c + 1u) / cols;   /* (v_len * (c + 1) / cols in 32
                                          * bits: a 64-bit multiply beside loads may corrupt a register,
                                          * base/bsp/docs/CPU.md) */
        int32_t a = 0, b = 0;
        for (; i < e; i++) {
            int32_t v = vdec(&pred, &idx, i);
            a = v < a ? v : a;
            b = v > b ? v : b;
        }
        lo[c] = (int8_t)(a >> 8);
        hi[c] = (int8_t)(b >> 8);
    }
    return v_len;
}
