/* SPDX-License-Identifier: MPL-2.0 */
/* WASP CHOPPER: the voice's engine (app/dsp/vox.c) on its own: a made-up vocal (16 tone bursts, its own tempo) set, played,
 * tapped, filtered, thrown at random settings. What it guards: a voice that plays, short taps heard, nothing off the
 * scale or not a number at any setting, OFF meaning untouched, what is not a voice turned away, the picture's columns */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vox.h"

static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); \
    printf(__VA_ARGS__); printf("\n"); } } while (0)
#define N 256u
#define RATE 22050u
#define BPM 160.0f
#define LEN 66150u                       /* (two bars at 160 BPM) */
static uint8_t adpcm[LEN / 2u + 1u];
static uint32_t slice[33], steps[16];
static float x[N], echo[N], work[N], bpm = 170.0f, peak;
static double pos, energy;
static int playing, bad;
static uint32_t seed = 1u;

static uint32_t rnd(uint32_t n)
{
    seed = seed * 1103515245u + 12345u;
    return (seed >> 16) % n;
}
/* IMA ADPCM, as the page's encoder writes it */
static const int16_t STEP[89] = {7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66,
    73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724,
    796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871,
    5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086,
    29794, 32767};
static void make(void)
{
    static const int8_t MOVE[8] = {-1, -1, -1, -1, 2, 4, 6, 8};
    int32_t pred = 0, idx = 0;
    uint32_t i;
    for (i = 0; i <= 16u; i++)
        slice[i] = LEN / 16u * i;
    slice[16] = LEN;
    for (i = 0; i < 16u; i++)
        steps[i] = 2u * i;
    for (i = 0; i < LEN; i++) {
        float t = (float)(i % (LEN / 16u)) / (float)RATE, env = expf(-t * 6.0f);
        int32_t s = (int32_t)(12000.0f * env * sinf(6.2831853f * (220.0f + 30.0f * (float)(i / (LEN / 16u))) * t));
        int32_t st = STEP[idx], d = s - pred, c = d < 0 ? 8 : 0, v = st >> 3;
        d = abs(d);
        if (d >= st) { c |= 4; d -= st; v += st; }
        if (d >= st >> 1) { c |= 2; d -= st >> 1; v += st >> 1; }
        if (d >= st >> 2) { c |= 1; v += st >> 2; }
        pred += c & 8 ? -v : v;
        pred = pred > 32767 ? 32767 : pred < -32768 ? -32768 : pred;
        idx += MOVE[c & 7];
        idx = idx < 0 ? 0 : idx > 88 ? 88 : idx;
        adpcm[i >> 1] = (uint8_t)(adpcm[i >> 1] | (c << (i & 1u ? 4 : 0)));
    }
}
static void set(void) { vox_set(adpcm, LEN, RATE, slice, 16u, 2u, (uint32_t)(BPM * 100.0f), steps); }
static void render(uint32_t blocks)      /* (peak, energy: of these blocks) */
{
    float sl = 44100.0f * 15.0f / bpm;
    peak = 0.0f;
    energy = 0.0;
    while (blocks--) {
        uint32_t i;
        if (playing)
            pos += (double)N / (double)sl;
        memset(x, 0, sizeof x);
        memset(echo, 0, sizeof echo);
        vox_render(x, echo, work, N, playing, (uint32_t)pos, (float)(pos - floor(pos)), sl);
        for (i = 0; i < N; i++) {
            if (!isfinite(x[i]) || !isfinite(echo[i]) || fabsf(x[i]) > 4.0f)
                bad++;
            peak = fabsf(x[i]) > peak ? fabsf(x[i]) : peak;
            energy += (double)x[i] * (double)x[i];
        }
    }
}
static void fresh(void)                  /* the voice, every setting as at the start, stopped */
{
    static brk_padset_t p;
    vox_pads(0u);
    vox_padcfg(&p, 0.0f, 0.0f, 0.0f, 0);
    vox_fx(0u, 0.0f, 0.0f, 0.0f);
    vox_filter(VF_SWEEP, 0.0f);
    vox_params(1.0f, 0.0f, VOX_CHOP, 1.0f);
    vox_stop();
    set();
    playing = 0;
    pos = 0.0;
    render(400u);
}
static void test_play(void)
{
    vox_set(0, 0u, 0u, 0, 0u, 0u, 0u, 0);
    vox_params(1.0f, 0.0f, VOX_CHOP, 1.0f);
    playing = 1;
    render(100u);
    CHECK(peak == 0.0f, "no voice: silent (%.3f)", (double)peak);
    fresh();
    CHECK(peak < 0.001f, "stopped: silent (%.3f)", (double)peak);
    playing = 1;
    render(400u);
    CHECK(peak > 0.2f && peak < 1.5f, "playing: heard, on the scale (%.3f)", (double)peak);
    vox_params(0.0f, 0.0f, VOX_CHOP, 1.0f);
    render(50u);
    render(100u);
    CHECK(peak < 0.001f, "level 0: silent (%.3f)", (double)peak);
}
static void test_taps(void)              /* (a tap of one block was lost between two 16ths) */
{
    uint32_t t, heard = 0u;
    fresh();
    vox_params(1.0f, 0.0f, VOX_KEYS, 1.0f);
    playing = 1;
    for (t = 0; t < 100u; t++) {
        int32_t k = (int32_t)rnd(16u);
        float a;
        render(40u + rnd(9u));
        vox_key(k, 1);
        render(1u + t % 6u);
        a = peak;
        vox_key(k, 0);
        render(16u);
        heard += (a > peak ? a : peak) > 0.01f;
    }
    CHECK(heard >= 95u, "short taps heard: %u of 100", heard);
}
static void test_filters(void)
{
    static const float AT[5] = {-1.0f, -0.5f, 0.02f, 0.5f, 1.0f};
    uint32_t k, a;
    double plain, e;
    fresh();
    playing = 1;
    render(700u);
    plain = energy;
    for (k = 0; k < VF_N; k++) {
        fresh();
        vox_filter(k, 0.0f);
        playing = 1;
        render(700u);
        CHECK(fabs(energy / plain - 1.0) < 0.001, "filter %u at 0 leaves the voice as it is (%.4f)", k, energy / plain);
        for (a = 0; a < 5u; a++) {
            fresh();
            bad = 0;
            vox_filter(k, AT[a]);
            playing = 1;
            render(700u);
            e = energy / plain;
            CHECK(!bad && e < 12.0, "filter %u at %.2f: on the scale (%d off, energy x %.2f)", k, (double)AT[a], bad, e);
        }
    }
}
static void test_refused(void)
{
    static const struct { uint32_t rate, ns; const char *what; } T[] = {
        {0u, 16u, "rate 0"}, {3999u, 16u, "rate 3999"}, {48001u, 16u, "rate 48001"},
        {RATE, 0u, "no slices"}, {RATE, VOX_SLICES + 1u, "a slice too many"}};
    uint32_t i;
    for (i = 0; i < sizeof T / sizeof T[0]; i++) {
        fresh();
        vox_set(adpcm, LEN, T[i].rate, slice, T[i].ns, 2u, (uint32_t)(BPM * 100.0f), steps);
        playing = 1;
        render(200u);
        CHECK(peak == 0.0f, "%s: turned away (%.3f)", T[i].what, (double)peak);
    }
}
static void test_peaks(void)
{
    static int8_t lo[241], hi[241];
    uint32_t c, cols, n = 0u;
    fresh();
    for (cols = 1u; cols <= 240u; cols += 239u) {
        memset(lo, 99, sizeof lo);
        CHECK(vox_peaks(lo, hi, cols) == LEN, "%u columns: the voice's length", cols);
        CHECK(lo[cols] == 99, "%u columns: none past the last", cols);
    }
    for (c = 0; c < 240u; c++)           /* (each burst loudest at its start: 15 columns a slice) */
        n += c % 15u == 0u && hi[c] - lo[c] > 60;
    CHECK(n == 16u, "the picture shows the 16 bursts (%u)", n);
    CHECK(vox_peaks(lo, hi, 0u) == 0u, "no columns: nothing");
}
static void test_scratch(void)           /* (26 Dec 2026) under it the sequence runs on; each kind sounds; a key's slice */
{
    static float a[2][400][N];
    uint32_t m, run, i, j;
    for (m = 0; m < BRK_SCRS; m++) {
        float diff = 0.0f, d = 0.0f, pk = 0.0f;
        for (run = 0; run < 2u; run++) {
            fresh();
            brk_scratch(8u | m | 2u << 4);
            playing = 1;
            for (i = 0; i < 400u; i++) {
                if (i == 80u)
                    vox_pads(run << PAD_TAPESTOP);
                if (i == 280u)
                    vox_pads(0u);
                if (m == SCR_HAND && i % 8u == 0u)
                    brk_scratch_jog(i / 8u % 4u < 2u ? 2 : -2);
                if (i == 160u && run)
                    CHECK(vox_slice() >= 0, "scratch %u: its slice for the screen", m);
                render(1u);
                memcpy(a[run][i], x, sizeof x);
            }
        }
        for (i = 82u; i < 400u; i++)
            for (j = 1; j < N; j++) {
                float o = fabsf(a[1][i][j] - a[0][i][j]);
                if (i > 281u)
                    diff = o > diff ? o : diff;
                else if (i < 280u) {
                    pk = fabsf(a[1][i][j]) > pk ? fabsf(a[1][i][j]) : pk;
                    o = fabsf(a[1][i][j] - a[1][i][j - 1]);
                    d = o > d ? o : d;
                }
            }
        CHECK(diff < 1e-5f, "scratch %u let go: the voice as if never held (%.6f off)", m, diff);
        CHECK(pk > 0.1f && d < 0.3f, "scratch %u: sounds (%.2f), no jump (%.3f; the bursts' own cuts 0.24)", m, pk, d);
    }
    fresh();
    brk_scratch(8u);
    vox_pads(1u << PAD_TAPESTOP);
    render(2u);
    vox_key(5, 1);
    render(40u);
    CHECK(vox_slice() == 5 && peak > 0.1f, "scratch, stopped: the key's slice (%d, %.2f)", (int)vox_slice(), peak);
    vox_key(5, 0);
    {                                    /* (keys changed under the hand: the fader shut between, no jump) */
        float d = 0.0f, last = x[N - 1u];
        for (i = 0; i < 600u; i++) {
            if (i % 7u == 0u)
                vox_key((int32_t)(i * 5u % 16u), 1);
            render(1u);
            for (j = 0; j < N; j++) {
                d = fabsf(x[j] - last) > d ? fabsf(x[j] - last) : d;
                last = x[j];
            }
        }
        CHECK(d < 0.3f, "scratch, a key every 40 ms: no jump (%.3f)", d);
    }
    vox_pads(0u);
    brk_scratch(0u);
}
static void test_random(void)            /* every knob, pad and key at random, voices changed as they play */
{
    static brk_padset_t p;
    uint32_t b, i;
    fresh();
    bad = 0;
    for (b = 0; b < 60000u; b++) {
        if (!rnd(12u))
            switch (rnd(11u)) {
            case 0: playing ^= 1; break;
            case 1: vox_key((int32_t)rnd(16u), 1); break;
            case 2: vox_key((int32_t)rnd(16u), 0); break;
            case 3: vox_pads(rnd(65536u)); break;
            case 4: vox_params((float)rnd(101u) * 0.01f, (float)rnd(25u) - 12.0f, rnd(VOX_MODES), (float)rnd(101u) * 0.01f); break;
            case 5: vox_fx(rnd(7u), (float)rnd(101u) * 0.01f, (float)rnd(201u) * 0.01f - 1.0f, (float)rnd(101u) * 0.01f); break;
            case 6: vox_filter(rnd(VF_N + 1u), (float)rnd(201u) * 0.01f - 1.0f); break;
            case 7: bpm = 40.0f + (float)rnd(260u); break;
            case 8: brk_scratch(rnd(3u) ? 8u | rnd(8u) | rnd(8u) << 4 : 0u); break;
            case 9: brk_scratch_jog((int32_t)rnd(21u) - 10); break;
            default:
                if (!rnd(3u))
                    set();
                for (i = 0; i < 3u; i++)
                    p.roll_div[i] = (uint8_t)rnd(12u);
                p.half_speed = (float)rnd(100u) * 0.01f;
                p.gate_len = (float)rnd(100u) * 0.01f;
                p.rnd_amount = (float)rnd(100u) * 0.01f;
                vox_padcfg(&p, (float)rnd(201u) * 0.01f - 1.0f, (float)rnd(100u) * 0.01f, (float)rnd(100u) * 0.01f, (int)rnd(2u));
            }
        render(1u);
    }
    bpm = 170.0f;
    CHECK(!bad, "60000 blocks at random: %d samples off the scale", bad);
}

/* the keys recorded into the pattern, and heard again from it (25 Dec 2026) */
static uint8_t lane[32][4];
static void lrender(uint32_t blocks)     /* (as the app: the pattern's place, what was played written) */
{
    uint32_t a, v;
    while (blocks--) {
        vox_pat((uint32_t)(pos + (double)N / (44100.0 * 15.0 / bpm)));
        render(1u);
        while (vox_rec_get(&a, &v))
            lane[a][2] = (uint8_t)((lane[a][2] & 7u) | v << 3);
    }
}
static void to16(double p)               /* (on to the 16th p) */
{
    while (pos < p)
        lrender(1u);
}
static void test_lane(void)
{
    uint32_t m, k, n;
    for (m = 0; m < 3u; m++) {           /* CHOP, KEYS, FREE */
        memset(lane, 0, sizeof lane);
        for (k = 0; k < 32u; k++)
            lane[k][2] = 5u;             /* (the step's own bits: kept) */
        fresh();
        vox_params(1.0f, 0.0f, m, 1.0f);
        vox_lane(&lane[0][2]);
        vox_rec(1);
        playing = 1;
        to16(3.5);
        vox_key(6, 1);
        to16(7.5);
        vox_key(6, 0);
        to16(11.5);
        vox_key(9, 1);
        lrender(1u);
        vox_key(9, 0);
        to16(20.0);
        vox_rec(0);
        CHECK(lane[4][2] >> 3 == 7u && lane[8][2] >> 3 == VOX_OFF && lane[12][2] >> 3 == 10u, "mode %u: written %u %u %u", m,
              lane[4][2] >> 3, lane[8][2] >> 3, lane[12][2] >> 3);
        for (k = n = 0; k < 32u; k++)
            n += (lane[k][2] & 7u) == 5u;
        CHECK(n == 32u, "mode %u: the steps' own bits kept", m);
        for (k = 1; k < 3u; k++) {       /* two rounds: heard where they were played */
            to16(32.0 * k + 5.0);
            CHECK(vox_slice() == 6, "mode %u round %u: key 7 (%d)", m, k, (int)vox_slice());
            to16(32.0 * k + 12.5);
            CHECK(vox_slice() == 9, "mode %u round %u: key 10 (%d)", m, k, (int)vox_slice());
            to16(32.0 * k + 18.0);
            CHECK(m ? vox_slice() < 0 : vox_slice() == 8 || vox_slice() == 9, "mode %u round %u: then %d", m, k, (int)vox_slice());
        }
        if (m == 1u) {                   /* a key held all the way over what is there: taken out */
            vox_rec(1);
            to16(99.5);
            vox_key(1, 1);
            to16(110.5);
            vox_key(1, 0);
            to16(113.0);
            vox_rec(0);
            for (k = n = 0; k < 32u; k++)
                n += lane[k][2] >> 3 && lane[k][2] >> 3 != VOX_OFF;
            CHECK(n == 1u && lane[4][2] >> 3 == 2u && lane[15][2] >> 3 == VOX_OFF, "over the old keys: %u", n);
        }
        vox_lane(0);
        to16(pos + 10.0);
        CHECK(m == 0u || vox_slice() < 0, "mode %u: no lane, no key", m);
    }
    /* anything in the lane, any key, any time: no NaN, nothing written outside */
    bad = 0u;
    fresh();
    playing = 1;
    vox_lane(&lane[0][2]);
    for (k = 0; k < 4000u; k++) {
        lane[rnd(32u)][2] = (uint8_t)rnd(256u);
        vox_rec(rnd(3u) != 0u);
        vox_params(1.0f, 0.0f, rnd(3u), 1.0f);
        vox_pads(rnd(4u) ? 0u : 1u << rnd(11u));
        vox_key((int32_t)rnd(16u), rnd(2u) != 0u);
        playing = rnd(20u) != 0u;
        lrender(1u + rnd(12u));
    }
    CHECK(!bad, "random lanes: %u bad samples", bad);
    vox_lane(0);
    vox_rec(0);
}
/* the slice editor: every slice's decoder state right where it was moved, in order, any move, any time */
static void test_move(void)
{
    uint32_t t, k, n = 0u;
    fresh();
    playing = 1;
    bad = 0u;
    for (t = 0; t < 3000u; t++) {
        int32_t d = (int32_t)rnd(4000u) - 2000;
        k = rnd(17u);
        (void)vox_move(k, t % 7u ? d : d * 1000);
        if (!(t % 3u))
            vox_key((int32_t)rnd(16u), (int)rnd(2u));
        render(rnd(4u));
        for (k = 0; k < 16u; k++)
            n += vox_sl(k) >= vox_sl(k + 1u) || (k && vox_st(k) <= vox_st(k - 1u)) || vox_st(k) > 31u;
    }
    CHECK(!n, "slices and their 16ths in order: %u not", n);
    CHECK(!bad, "moved while playing: %u bad samples", bad);
    CHECK(vox_sl(16u) == LEN && vox_sl(99u) == LEN, "the end stays");
    CHECK(vox_move(16u, 5) == 0u, "no slice 17");
    /* one slice moved on by a quarter: it sounds as a voice cut there from the start */
    {
        static float a[40];
        uint32_t cut[17], i;
        for (i = 0; i < 17u; i++)
            cut[i] = slice[i];
        cut[5] += LEN / 64u;
        fresh();
        (void)vox_move(5u, (int32_t)(LEN / 64u));
        vox_key(5, 1);
        for (i = 0; i < 40u; i++) {
            render(1u);
            a[i] = peak;
        }
        fresh();
        vox_set(adpcm, LEN, RATE, cut, 16u, 2u, (uint32_t)(BPM * 100.0f), steps);
        vox_params(1.0f, 0.0f, VOX_CHOP, 1.0f);
        render(400u);
        vox_key(5, 1);
        for (i = n = 0; i < 40u; i++) {
            render(1u);
            n += fabsf(a[i] - peak) > 1e-6f;
        }
        CHECK(!n, "moved as cut there: %u blocks differ", n);
    }
}
int main(void)
{
    make();
    test_play();
    test_taps();
    test_filters();
    test_refused();
    test_peaks();
    test_lane();
    test_move();
    test_scratch();
    test_random();
    printf("%d of %d checks passed\n", checks - fails, checks);
    return fails ? 1 : 0;
}
