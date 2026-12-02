/*
 * Fullbore - LV2 test harness
 *
 * Loads the plugin with the raw LV2 C API, exercises the DSP with a few
 * control/audio scenarios and checks the results against the analytic
 * behaviour of the circuit (Full-Drive 2 MOSFET: R6 22k + DRIVE 500k over
 * C7 68n + R10 4k7, TS tone stage, the standard/MOSFET clippers, Comp Cut,
 * Flat Mids, the boost channel).
 *
 * Usage: ./fb_test /path/to/fullbore.lv2/fullbore_dsp.so
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <dlfcn.h>

#include "lv2host.h"

typedef struct _LV2_Descriptor LV2_Descriptor;
typedef void *LV2_Handle;

struct _LV2_Descriptor {
  const char *plugin_uri;
  LV2_Handle (*instantiate)(const LV2_Descriptor *, double, const char *,
                            const void *const *);
  void (*connect_port)(LV2_Handle, unsigned int, void *);
  void (*activate)(LV2_Handle);
  void (*run)(LV2_Handle, unsigned int);
  void (*deactivate)(LV2_Handle);
  void (*cleanup)(LV2_Handle);
  void *reserved;
};

/* DPF port layout: audio in, audio out, parameters, lv2:enabled */
enum { VOLUME, DRIVE, TONE, BOOST, BOOSTON, CLIP, MODE, ERA, NCTRL };
#define P_IN      0
#define P_OUT     1
#define P_CTRL0   2
#define P_ENABLED 10

#define BLOCK 1024

static int failures = 0;
static const LV2_Descriptor *desc;
static float ctrl[NCTRL];
static float enabled = 1.0f;
static float in[BLOCK], out[BLOCK];

static void
check(int ok, const char *msg)
{
  printf("%s: %s\n", ok ? "PASS" : "FAIL", msg);
  if (!ok)
    ++failures;
}

static void
defaults(void)
{
  ctrl[VOLUME] = 5.0f;
  ctrl[DRIVE] = 4.0f;
  ctrl[TONE] = 5.0f;
  ctrl[BOOST] = 0.0f;
  ctrl[BOOSTON] = 0.0f;
  ctrl[CLIP] = 1.0f;
  ctrl[MODE] = 1.0f;   /* Vintage */
  ctrl[ERA] = 1.0f;    /* 2009 */
}

static LV2_Handle
open_plugin(double sr)
{
  LV2_Handle h = desc->instantiate(desc, sr, NULL,
                                   (const void *const *)host_get_features(BLOCK));
  if (!h)
    return NULL;
  for (int i = 0; i < NCTRL; ++i)
    desc->connect_port(h, P_CTRL0 + i, &ctrl[i]);
  enabled = 1.0f;
  desc->connect_port(h, P_ENABLED, &enabled);
  desc->connect_port(h, P_OUT, out);
  desc->connect_port(h, P_IN, in);
  desc->activate(h);
  return h;
}

static void
close_plugin(LV2_Handle h)
{
  desc->deactivate(h);
  desc->cleanup(h);
}

/* Render `total` samples of `sig` through `h` in fixed BLOCK chunks
   (pat == NULL) or in the repeating block-size pattern `pat`. A host may
   run in freewheeling/offline mode and pick any block size, so the output
   must not depend on the chunking. */
static void
render_blockpattern(LV2_Handle h, const float *sig, float *dst, int total,
                    const int *pat, int npat)
{
  int pos = 0, k = 0;
  while (pos < total) {
    int n = pat ? pat[k++ % npat] : BLOCK;
    if (n > total - pos)
      n = total - pos;
    memcpy(in, sig + pos, (size_t)n * sizeof(float));
    desc->run(h, (uint32_t)n);
    memcpy(dst + pos, out, (size_t)n * sizeof(float));
    pos += n;
  }
}

/* Run a sine of the given frequency and amplitude (V rms) for ~0.6 s,
   return the output rms over the last block; *finite reports NaN/Inf,
   *peak / *neg are the largest positive / negative sample. */
static double
sine_rms(LV2_Handle h, double sr, double freq, double amp, int *finite,
         double *peak, double *neg)
{
  static long phase = 0;
  int nblocks = (int)(0.6 * sr / BLOCK) + 1;
  double acc = 0, mx = 0, mn = 0;
  *finite = 1;
  for (int b = 0; b < nblocks; ++b) {
    for (int i = 0; i < BLOCK; ++i, ++phase)
      in[i] = (float)(amp * sqrt(2.0) * sin(2.0 * M_PI * freq * phase / sr));
    desc->run(h, BLOCK);
    for (int i = 0; i < BLOCK; ++i) {
      if (!isfinite(out[i]))
        *finite = 0;
      if (out[i] > mx) mx = out[i];
      if (out[i] < mn) mn = out[i];
    }
  }
  for (int i = 0; i < BLOCK; ++i)
    acc += (double)out[i] * out[i];
  if (peak) *peak = mx;
  if (neg) *neg = mn;
  return sqrt(acc / BLOCK);
}

static double
db(double x)
{
  return 20.0 * log10(x + 1e-30);
}

/* 2nd harmonic level relative to the fundamental (dB) for a steady sine:
   the more asymmetric the clipper, the stronger the even harmonics. */
static double
h2_ratio(LV2_Handle h, double sr, double f, double amp)
{
  static long phase = 0;
  const int per = (int)lround(sr / f), n = 20 * per;
  static double y[4096];
  double re1 = 0, im1 = 0, re2 = 0, im2 = 0;
  int k = 0;
  for (int b = 0; b < 40; ++b) {
    for (int i = 0; i < BLOCK; ++i, ++phase)
      in[i] = (float)(amp * sqrt(2.0) * sin(2.0 * M_PI * f * phase / sr));
    desc->run(h, BLOCK);
    for (int i = 0; i < BLOCK && k < n; ++i, ++k)
      y[k] = out[i];
  }
  for (int i = 0; i < n; ++i) {
    const double p1 = 2.0 * M_PI * f * i / sr;
    re1 += y[i] * cos(p1); im1 += y[i] * sin(p1);
    re2 += y[i] * cos(2 * p1); im2 += y[i] * sin(2 * p1);
  }
  return db(hypot(re2, im2) / (hypot(re1, im1) + 1e-30));
}

/* small-signal gain (dB) at a frequency with the given controls */
static double
gain(LV2_Handle h, double sr, double f, double amp, int *fin)
{
  double p, n;
  double r = sine_rms(h, sr, f, amp, fin, &p, &n);
  return db(r / amp);
}

int
main(int argc, char **argv)
{
  if (argc < 2) {
    fprintf(stderr, "usage: %s plugin.so\n", argv[0]);
    return 1;
  }
  void *lib = dlopen(argv[1], RTLD_NOW);
  if (!lib) {
    fprintf(stderr, "cannot dlopen %s: %s\n", argv[1], dlerror());
    return 1;
  }
  const LV2_Descriptor *(*desc_fn)(unsigned int) =
    (const LV2_Descriptor * (*)(unsigned int)) dlsym(lib, "lv2_descriptor");
  desc = desc_fn ? desc_fn(0) : NULL;
  check(desc != NULL && desc->plugin_uri != NULL, "lv2_descriptor(0)");
  if (!desc)
    return 1;
  check(desc_fn(1) == NULL, "single plugin in the library");

  const double SR = 48000;
  int fin;
  double r, r1, r2, peak, neg;

  defaults();
  LV2_Handle h = open_plugin(SR);
  check(h != NULL, "instantiate @48k");
  if (!h)
    return 1;

  /* --- startup: no thump --------------------------------------------- */
  {
    memset(in, 0, sizeof in);
    desc->run(h, BLOCK);
    double mx = 0;
    for (int i = 0; i < BLOCK; ++i)
      mx = fmax(mx, fabs(out[i]));
    check(mx < 1e-5, "startup: no thump");
  }

  /* --- silence in -> silence out ------------------------------------- */
  r = sine_rms(h, SR, 440, 0.0, &fin, NULL, NULL);
  check(fin && r < 1e-6, "silent input gives silent output");

  /* --- default small-signal gain ------------------------------------- */
  /* analytic: gain stage (DRIVE 4 = 200k + 22k over 4k7 + 68n) plus the
     tone stage at noon and VOLUME 5 -> +22.1 dB at 1 kHz */
  defaults();
  r = gain(h, SR, 1000, 2e-4, &fin);
  printf("      default gain 1 kHz = %+.2f dB\n", r);
  check(fin && r > 21.1 && r < 23.1, "default gain ~+22.1 dB at 1 kHz");

  /* --- DRIVE range ---------------------------------------------------- */
  /* analytic at 1 kHz, tone 10, volume 10: DRIVE 0 +14.7, DRIVE 10 +40.4 */
  ctrl[TONE] = 10.0f; ctrl[VOLUME] = 10.0f;
  ctrl[DRIVE] = 0.0f;
  r = gain(h, SR, 1000, 2e-4, &fin);
  printf("      DRIVE 0  = %+.2f dB (expect +14.7)\n", r);
  check(fin && r > 13.5 && r < 15.9, "DRIVE 0 gain");
  ctrl[DRIVE] = 10.0f;
  r = gain(h, SR, 1000, 2e-4, &fin);
  printf("      DRIVE 10 = %+.2f dB (expect +40.4)\n", r);
  check(fin && r > 39.2 && r < 41.6, "DRIVE 10 gain");
  defaults();

  /* --- VOLUME --------------------------------------------------------- */
  ctrl[VOLUME] = 0.0f;
  r = sine_rms(h, SR, 1000, 0.05, &fin, NULL, NULL);
  check(fin && r < 1e-5, "VOLUME 0 mutes");
  ctrl[VOLUME] = 10.0f;
  r1 = gain(h, SR, 1000, 2e-4, &fin);
  ctrl[VOLUME] = 5.0f;
  r2 = gain(h, SR, 1000, 2e-4, &fin);
  printf("      VOLUME 10 vs 5 = %+.2f dB\n", r1 - r2);
  check(fin && fabs((r1 - r2) - 6.02) < 0.4, "VOLUME 10 = +6 dB over 5");
  defaults();

  /* --- TONE ----------------------------------------------------------- */
  /* analytic at 1 kHz (DRIVE 2, VOLUME 10): CUT -? dB, treble +? dB */
  {
    ctrl[VOLUME] = 10.0f; ctrl[DRIVE] = 2.0f;
    ctrl[TONE] = 0.0f;
    r1 = gain(h, SR, 1000, 2e-4, &fin);
    ctrl[TONE] = 10.0f;
    r2 = gain(h, SR, 1000, 2e-4, &fin);
    printf("      TONE 0 -> 10 at 1 kHz: %+.1f dB\n", r2 - r1);
    check(fin && r2 - r1 > 7.0 && r2 - r1 < 13.0,
          "TONE spans ~10 dB at 1 kHz");
    defaults();
  }

  /* --- ERA: the 2007 47n gain leg (720 Hz) vs the 2009 68n (498 Hz) --- */
  /* analytic at 100 Hz (DRIVE 4, TONE 10, VOLUME 10): 2009 +18.7,
     2007 +15.6 */
  {
    ctrl[TONE] = 10.0f; ctrl[VOLUME] = 10.0f;
    ctrl[ERA] = 1.0f;
    r1 = gain(h, SR, 100, 2e-4, &fin);
    ctrl[ERA] = 0.0f;
    r2 = gain(h, SR, 100, 2e-4, &fin);
    printf("      ERA 2009/2007 at 100 Hz: %+.2f / %+.2f dB\n", r1, r2);
    check(fin && r1 > 17.5 && r1 < 19.9, "2009 low-mid gain");
    check(fin && r2 > 14.4 && r2 < 16.8, "2007 low-mid gain");
    check(fin && r1 - r2 > 2.0, "2007 cuts more low-mid than 2009");
    defaults();
  }

  /* --- Flat Mids: the 10n + 150k feedback path ------------------------ */
  /* analytic at 1 kHz (DRIVE 4, TONE 10, VOLUME 10): Vintage +33.2,
     FM +27.2 */
  {
    ctrl[TONE] = 10.0f; ctrl[VOLUME] = 10.0f;
    ctrl[MODE] = 1.0f;
    r1 = gain(h, SR, 1000, 2e-4, &fin);
    ctrl[MODE] = 2.0f;
    r2 = gain(h, SR, 1000, 2e-4, &fin);
    printf("      Vintage -> Flat Mids at 1 kHz: %+.2f dB\n", r2 - r1);
    check(fin && r1 - r2 > 4.5 && r1 - r2 < 7.5,
          "Flat Mids reduces the mid gain (10n/150k)");
    defaults();
  }

  /* --- boost channel -------------------------------------------------- */
  /* analytic at 1 kHz (DRIVE 4, TONE 10, VOLUME 10): +33.2 dB without
     boost, +47.4 dB with BOOST 10 in series */
  {
    ctrl[TONE] = 10.0f; ctrl[VOLUME] = 10.0f;
    r1 = gain(h, SR, 1000, 2e-5, &fin);
    ctrl[BOOSTON] = 1.0f; ctrl[BOOST] = 10.0f;
    r2 = gain(h, SR, 1000, 2e-5, &fin);
    printf("      boost 10 vs off: %+.2f dB\n", r2 - r1);
    check(fin && r2 - r1 > 12.0 && r2 - r1 < 16.5,
          "boost channel adds ~14 dB of feedback");
    defaults();
  }

  /* --- Comp Cut: no clipper, the op-amp hits its rails ----------------- */
  {
    ctrl[DRIVE] = 10.0f; ctrl[TONE] = 10.0f; ctrl[VOLUME] = 10.0f;
    ctrl[MODE] = 1.0f;
    double r_vintage = sine_rms(h, SR, 1000, 0.3, &fin, &peak, &neg);
    double pk_vintage = peak;
    ctrl[MODE] = 0.0f;
    double r_cc = sine_rms(h, SR, 1000, 0.3, &fin, &peak, &neg);
    printf("      Comp Cut rms %.2f vs Vintage %.2f (peak %.2f)\n",
           r_cc, r_vintage, peak);
    check(fin && peak > 3.0 && peak < 3.7, "Comp Cut reaches the 4558 rails");
    check(fin && r_cc > 1.4 * r_vintage, "Comp Cut is much louder than Vintage");
    /* the clipping switch must not matter in Comp Cut */
    ctrl[CLIP] = 0.0f;
    double r_cc_std = sine_rms(h, SR, 1000, 0.3, &fin, NULL, NULL);
    printf("      Comp Cut clip=1 %.3f vs clip=0 %.3f\n", r_cc, r_cc_std);
    check(fabs(r_cc - r_cc_std) < 0.01 * r_cc, "Comp Cut ignores the CLIP switch");
    defaults();
  }

  /* --- clippers: standard pair vs the MOSFETs ------------------------- */
  {
    ctrl[DRIVE] = 10.0f; ctrl[TONE] = 10.0f; ctrl[VOLUME] = 10.0f;
    ctrl[CLIP] = 0.0f;
    double r_std = sine_rms(h, SR, 1000, 0.3, &fin, &peak, &neg);
    double pk_std = peak, mn_std = neg, h2_std, h2_mos;
    h2_std = h2_ratio(h, SR, 1000, 0.3);
    ctrl[CLIP] = 1.0f;
    double r_mos = sine_rms(h, SR, 1000, 0.3, &fin, &peak, &neg);
    h2_mos = h2_ratio(h, SR, 1000, 0.3);
    printf("      standard +%.2f/%.2f rms %.3f h2 %.1f dB | mosfet +%.2f/%.2f rms %.3f h2 %.1f dB\n",
           pk_std, mn_std, r_std, h2_std, peak, neg, r_mos, h2_mos);
    check(fin && pk_std > 0.7 && pk_std < 1.4, "standard clipper clamps ~1 V");
    /* the traced 2009 MOSFET pair clips the positive side at Vth + a diode
       (~2.5 V) and the negative side through the body diode (~1.2 V) */
    check(fin && peak > 2.0, "MOSFET clipper has much more positive headroom");
    check(fin && r_mos > 1.3 * r_std, "MOSFET mode is the louder, more open one");
    check(fin && h2_mos > h2_std + 5.0,
          "MOSFET clipping is more asymmetric (stronger 2nd harmonic)");
    defaults();
  }

  /* --- bypass (lv2:enabled): click-free crossfade to exact dry --------- */
  {
    char msg[200];
    long ph = 0;
    double wetstep = 0, drystep = 0, fadestep = 0, maxdiff = 0, prev = 0;
    enabled = 1.0f;
    for (int b = 0; b < 48; ++b) {
      for (int i = 0; i < BLOCK; ++i, ++ph)
        in[i] = (float)(0.05 * sin(2.0 * M_PI * 220.0 * ph / SR));
      desc->run(h, BLOCK);
      for (int i = 1; i < BLOCK; ++i) {
        if (b == 47)
          wetstep = fmax(wetstep, fabs(out[i] - out[i - 1]));
        drystep = fmax(drystep, fabs(in[i] - in[i - 1]));
      }
      prev = out[BLOCK - 1];
    }
    enabled = 0.0f;
    for (int b = 0; b < 4; ++b) {
      for (int i = 0; i < BLOCK; ++i, ++ph)
        in[i] = (float)(0.05 * sin(2.0 * M_PI * 220.0 * ph / SR));
      desc->run(h, BLOCK);
      for (int i = 0; i < BLOCK; ++i) {
        if (b < 2)
          fadestep = fmax(fadestep, fabs(out[i] - prev));
        prev = out[i];
        if (b >= 2)
          maxdiff = fmax(maxdiff, fabs((double)out[i] - in[i]));
      }
    }
    snprintf(msg, sizeof msg,
             "bypass fade: max step %.5f (wet %.5f, dry %.5f): no click",
             fadestep, wetstep, drystep);
    check(fadestep <= 1.2 * fmax(wetstep, drystep), msg);
    check(maxdiff < 1e-6, "bypassed: output == input after the 10 ms fade");
    enabled = 1.0f;
    r = sine_rms(h, SR, 440, 0.05, &fin, NULL, NULL);
    check(fin && r > 0.05, "re-enabled: effect back");
  }
  defaults();

  /* --- long run with random control changes --------------------------- */
  int stable = 1;
  srand(1);
  for (int b = 0; b < 2048 && stable; ++b) {
    if (b % 16 == 0) {
      ctrl[VOLUME] = rand() % 1001 / 100.0f;
      ctrl[DRIVE] = rand() % 1001 / 100.0f;
      ctrl[TONE] = rand() % 1001 / 100.0f;
      ctrl[BOOST] = rand() % 1001 / 100.0f;
      ctrl[BOOSTON] = rand() % 2;
      ctrl[CLIP] = rand() % 2;
      ctrl[MODE] = rand() % 3;
      ctrl[ERA] = rand() % 2;
    }
    for (int i = 0; i < BLOCK; ++i)
      in[i] = (rand() % 2001 / 1000.0f - 1.0f) * 0.8f;
    desc->run(h, BLOCK);
    for (int i = 0; i < BLOCK; ++i)
      if (!isfinite(out[i]) || fabsf(out[i]) > 20.0f)
        stable = 0;
  }
  check(stable, "2048 blocks noise + random controls: finite, bounded");
  close_plugin(h);

  /* --- other sample rates -------------------------------------------- */
  const double rates[] = { 44100, 88200, 96000, 192000 };
  for (int i = 0; i < 4; ++i) {
    char msg[140];
    defaults();
    LV2_Handle h2 = open_plugin(rates[i]);
    r = h2 ? gain(h2, rates[i], 1000, 2e-4, &fin) : -99;
    snprintf(msg, sizeof msg, "@%.0f Hz: finite, +22.1 dB at 1 kHz (%+.2f dB)",
             rates[i], r);
    check(h2 && fin && r > 21.0 && r < 23.2, msg);
    if (h2)
      close_plugin(h2);
  }

  /* ---- freewheeling: block size must not change the output ----------- */
  {
    static float sig[4096], fixed[4096], patched[4096];
    const int pat[] = { 1, 3, 7, 33, 2, BLOCK - 1, 5, BLOCK / 2 };
    char msg[160];
    for (int i = 0; i < 4096; ++i)
      sig[i] = (i == 0) ? 0.5f : (i == 700) ? -0.25f : 0.0f;
    defaults();
    LV2_Handle ha = open_plugin(48000.0);
    render_blockpattern(ha, sig, fixed, 4096, NULL, 0);
    close_plugin(ha);
    defaults();
    LV2_Handle hb = open_plugin(48000.0);
    render_blockpattern(hb, sig, patched, 4096, pat,
                        (int)(sizeof pat / sizeof pat[0]));
    close_plugin(hb);
    double maxdiff = 0.0;
    for (int i = 0; i < 4096; ++i) {
      double d = fabs(fixed[i] - patched[i]);
      if (d > maxdiff)
        maxdiff = d;
    }
    snprintf(msg, sizeof msg,
             "block size 1..%d does not change the output (maxdiff %.1e)",
             BLOCK, maxdiff);
    check(ha && hb && maxdiff < 1e-6, msg);
  }

  dlclose(lib);
  printf("\n%s (%d failure%s)\n", failures ? "TESTS FAILED" : "ALL TESTS PASSED",
         failures, failures == 1 ? "" : "s");
  return failures ? 1 : 0;
}
