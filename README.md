# Fullbore

<p align="center"><img src="screenshot.png" width="420" alt="Fullbore pedal face"></p>

**Fullbore** is an emulation of the **Fulltone Full-Drive 2 MOSFET**
overdrive (the 2009 revision, with a switch for the 2007 revision) as an
LV2 / VST3 / CLAP plugin and a JACK standalone app:

* the 2009 circuit as traced from a real unit (SN 13685): a JRC4558 Tube
  Screamer derivative with **R6 22k + DRIVE 500k over C7 68n + R10 4k7**,
* the **Standard** clipper (1N4005 / 1N4148) and the **MOSFET** clipper
  (diode-connected 2N7000s, 1N4005 in series), solved as a circuit,
* the three-way **Comp Cut / Vintage / Flat Mids** switch (the first
  disconnects the clipper, the third adds the 10n + 150k feedback path),
* the footswitchable **BOOST** channel: a second gain setting in series
  with DRIVE, on its own 1 M pot,
* the Tube Screamer tone stack (25k pot, 220n + 220R) and the discrete
  2SC1815 input/output buffers,
* an extra **ERA** switch for the 2007 unit (47n gain leg, 720 Hz mid
  emphasis, a germanium diode in the standard clipper).

The name is ours; the pedal is referred to only as the emulated circuit.
The paint job, lettering and the ERA switch are ours too.

## Signal path

Designators follow Bernhard d'Uur's trace of the 2009 unit; the Madbean
*Deadringer 2022* schematic (FD-2 Mos. Ed.) and the drdFX *Emptyness*
clone were used to confirm the topology, and DMM readings of a 2004 unit
("FooltoneFooldrive2") to confirm the pot values.

```
 in --C2 47n--+-- Q1 2SC1815 emitter follower --C4 1u--+-- U1a (+)   [1]
              |  R1 1M / C1 10p, R3 1M to Vref, R2 10k  |  R5 10k
             gnd                                       gnd  to Vref

 U1a: non-inverting clipper stage
   (-) --C7 68n (2007: 47n)-- R10 4k7 -- Vref          (gain leg)
   (-) --R6 22k-- drive node -- DRIVE 500k -- out      [2]
   drive node -- BOOST 1M + R8 22k -- (boost stomp)     [3]
   (-) --51p-- out                                      [4]
   (-) -- clipper -- out                                [5]
   drive node --C17 10n-- R15 150k-- out (Flat Mids)    [6]

 U1b: Tube Screamer tone stage
   out --> R9 1k --> tone node; C7 220n to gnd, R10 10k to Vref
   TONE 25k: tone node -- pot -- U1b (-), wiper --C8 220n-- R11 220R-- gnd
   R12 1k from U1b (-) to pin 7

 U1b --> C10 1u --> R13 1k --> VOLUME 100k (cold end at Vref)
     --> C11 100n --> Q4 2SC1815 --> R20 100R --> C12 10u --> out
     (R18 510k bias, R19 10k, R21 82k load)
```

1. Emitter follower biased by R3/R2 at half supply; C4 and R5 make a
   ~16 Hz highpass into the gain stage.
2. The drive pot is a rheostat (500k linear, B taper) from the drive node
   to the op-amp output. With R6 it sets the feedback resistance:
   **R_fb = 22k + 500k·DRIVE**.
3. The boost stomp shorts the boost network out; engaged, it puts
   **1M·BOOST + 22k** in series with the drive pot. The 10u no-pop cap in
   the boost path has a corner below 0.1 Hz and is omitted.
4. 51p across the gain stage (the "TS" feedback cap, 47p in a TS).
5. The clipper: see the table below.
6. Flat Mids: a 10n + 150k feedback path from the drive node to the
   output, i.e. 150k in parallel with the drive pot above 106 Hz. It
   lowers the gain at mid and high frequencies and cancels the TS-style
   mid hump (the "proprietary feedback circuit" of the manual).

### Clipping pairs

| Mode    | Era  | u > 0 (out above the inverting node)      | u < 0                     |
|---------|------|-------------------------------------------|---------------------------|
| Standard| 2009 | D1 1N4148                                 | D2 1N4005                 |
| Standard| 2007 | D1 1N4005                                 | D2 1N4005 + 1N34A         |
| MOSFET  | 2009 | Q3 2N7000 channel + D9 1N4005             | Q2 body diode + D6 1N4005 |
| MOSFET  | 2007 | Q3 2N7000 channel + 1N34A                 | Q2 body diode + 1N34A     |

The MOSFET pair is two diode-connected 2N7000s (gate tied to drain) in
anti-parallel with a series diode each, exactly as traced. That makes the
MOSFET mode **asymmetric**: the positive side clamps on the channel's
square-law knee (Vth 2.1 V plus a diode), the negative side on the body
diode plus a diode. The model reproduces this (~+2.5 V / −1.1 V at
100 µA) and the stronger second harmonic it produces. See "deviations"
for the conflict with Fulltone's own description.

### Measured behaviour (48 kHz)

| Setting                                            | Result              |
|----------------------------------------------------|---------------------|
| DRIVE 0, TONE 10, VOLUME 10, 1 kHz                 | +14.7 dB            |
| DRIVE 4 (default), 1 kHz                            | +22.1 dB            |
| DRIVE 10, TONE 10, VOLUME 10, 1 kHz                | +40.4 dB            |
| Flat Mids instead of Vintage, DRIVE 4, 1 kHz       | −6.1 dB             |
| Boost 10 engaged, DRIVE 4, 1 kHz                   | +14.2 dB            |
| TONE 0 → 10, DRIVE 2, 1 kHz                        | 10.2 dB             |
| ERA 2007 vs 2009, DRIVE 4, 100 Hz                  | −2.9 dB (2007)      |
| Standard clipper (stage output, hot input)         | ±~0.5 V, output ±1 V |
| MOSFET clipper (stage output, hot input)           | ~+2.5 V / −1.1 V    |
| Comp Cut (stage output, hot input)                 | ±3.2 V (4558 rails) |
| CPU, 48 kHz, mono, 256-sample blocks               | 0.15 % of one core  |

## Controls

| Control | Range | Notes |
|---------|-------|-------|
| VOLUME  | 0–10  | 100k linear pot, cold end at Vref, wiper into the output buffer |
| DRIVE   | 0–10  | 500k linear pot in the feedback loop (B taper on the pedal) |
| TONE    | 0–10  | 25k TS tone pot; 12–1 o'clock is the neutral range |
| BOOST   | 0–10  | 1M pot in series with DRIVE when the boost channel is on |
| BOOST ON| Off/On| The boost footswitch |
| CLIP    | Standard / MOSFET | The clipping pair |
| MODE    | Comp Cut / Vintage / Flat Mids | The three-way mode switch |
| ERA     | 2007 / 2009 | Extra: the two traced MOSFET revisions |
| ON/OFF  | —     | Bypass (10 ms crossfade, DSP keeps running) |

Comp Cut disconnects the clipper; the JRC4558 then clips on its own
rails and the pedal becomes a loud, open boost (the manual warns that it
is "anything-but transparent"). Flat Mids works with either clipping
pair; the CLIP switch has no effect in Comp Cut.

## Presets

| Preset | Mode | DRIVE/TONE/VOL | Source |
|---|---|---|---|
| Vintage (default) | Vintage, MOSFET, 2009 | 4 / 5 / 5 | The 2009 unit at its defaults |
| Vintage standard | Vintage, Standard, 2009 | 5 / 4 / 5 | The 1990s silicon pair, for a pushed amp |
| Flat mids clean | Flat Mids, MOSFET, 2009 | 2.5 / 5.5 / 6.5 | The manual's FM description at low drive |
| Comp cut boost | Comp Cut, 2009 | 5 / 5 / 3.5 | The manual/reviews: much louder, VOLUME pulled back |
| Boost lead | Vintage, MOSFET, 2009, boost on | 4 / 5 / 5, BOOST 6 | The boost footswitch as a solo lift |
| 2007 standard | Vintage, Standard, 2007 | 5 / 4.5 / 5 | The 2007 revision (720 Hz, Ge) |

The pedal has no published artist settings. John Mayer, Joe Satriani,
J Mascis and St. Vincent are documented users of the Full-Drive 2 (the
Satriani unit was a pre-MOSFET one), but no knob positions are published
for it, so none are invented here. The presets above are the
manufacturer's documented mode descriptions plus house settings, each
labelled as such in `presets/fullbore.json`.

## Deviations and estimates

Faithful-first, so everything below is a deliberate simplification or a
documented uncertainty:

* **Ideal supply.** 9 V and Vref = 4.5 V are ideal; the reverse-protection
  diode and the decoupling network only matter for the bias. The JRC4558
  output swing is a smooth ±3.6 V limiter (the BluesFuse convention).
* **Diode models.** 1N4148: Is 2.52 nA, n 1.752; 1N4005: Is 7.02 nA,
  n 1.8; 1N34A (2007): Is 1.6 µA, n 1.5 (estimated; Vf ≈ 0.25 V at 1 mA).
  The 2N7000 body diode is estimated (Is 2.5 nA, n 1.8); its channel uses
  Vth 2.1 V and K 0.07 A/V² (from Id(on) 0.2 A at Vgs 4.5 V).
* **Clipper solve.** The linear feedback voltage `u` includes the 51p,
  while the diode solve uses the DC feedback resistance — the house
  approximation (BluesFuse); exact below ~2 kHz, slightly optimistic in
  the top octave.
* **MOSFET asymmetry conflict.** Fulltone described the MOSFET mode as
  clipping "in a slightly more symmetrical manner" than the original's
  asymmetrical silicon pair. The traced 2009 and 2017 units (and the
  redrawn Bassdrive/Deadringer schematics) all show the gate tied to the
  drain, which puts one direction on the channel knee and the other on
  the body diode — a strongly asymmetric clipper, and that is what the
  model does. If you prefer the "more symmetrical" reading, use the
  standard 2009 clipper, whose two diodes differ by only ~0.05 V.
* **Tone pot taper.** The traced units mount a 25k pot marked "W"; Aion
  FX (who traced the same family) notes that the Full-Drive used a 25k
  **linear** pot where a TS uses a 20k W, and the tagboard and Emptyness
  part lists agree. Modelled linear (the W taper is 50/50 at noon anyway).
* **Boost no-pop cap.** C6 10u in the boost path (corner < 0.1 Hz) is
  omitted; the boost switch therefore changes the coefficients directly.
* **Input buffer.** The 2017 unit's 2N5457 JFET input is not modelled;
  ERA only covers 2007/2009 (both BJT).
* **Noise, part tolerances and pot tapers** beyond the above are not
  modelled. The pedal runs at 9 V in the model (the real one accepts
  9–18 V; 18 V raises the rails and the headroom).

## Building

```sh
git submodule update --init --recursive
make                      # bin/: LV2 (+ modgui), VST3, CLAP, JACK app
make NOUI=true            # DSP only, for build hosts without cairo/X11
make install INSTALL_DIR=~/.lv2
make install-all          # also VST3, CLAP and the JACK app
```

Requires a C++11 compiler, make, cairo (`libcairo2-dev` / `brew install
cairo`) for the UI, and DPF (the submodule). `make tf` (sympy) and
`make dsp` (the guitarix `dsp2cc`) only regenerate the checked-in
`src/fullbore_tf.lib` and `src/fullbore.cc`; `make presets` regenerates
`plugins/Fullbore/Presets.hpp` from `presets/fullbore.json`; `make brand`
regenerates the wordmark path table (fontTools); `make modgui` and
`make screenshot` re-render the artwork.

## Testing

`make test-all` runs:

* `make test` – the LV2 C-API harness: startup thump, silence, the
  small-signal gains above (derived from the circuit), the DRIVE range,
  VOLUME and TONE laws, the ERA difference, the Flat Mids drop, the boost
  channel, Comp Cut's rails and its independence from CLIP, the two
  clippers' levels and second-harmonic asymmetry, a click-free bypass
  with exact dry, 2048 blocks of noise with random controls, and
  44.1/88.2/96/192 kHz.
* `make test-clap`, `make test-ui` (the real UI under Xvfb + XTest:
  drags, wheel, double-click, the toggles/footswitches, resizing,
  letterboxing) and `make test-modgui` (headless Chrome vs the cairo
  artwork, per control).

It has also been checked in a real host: `jalv.gtk3` under a dummy JACK
server loads the LV2 and shows the UI, and Carla's discovery finds the
VST3 (`Fullbore`, distortion, id 915226975).

## GUI

Scalable vector artwork (cairo) in a 280×400 design space, resizable from
0.5× with the aspect ratio kept and HiDPI aware. Knobs drag (Shift:
fine), take the wheel and double-click to reset; the three mini toggles
step on click; the footswitches toggle. On Linux the LV2 UI is X11; under
Wayland it runs through XWayland (LV2 has no Wayland UI type). The same
drawing code renders the modgui (`modgui/`, film strips at 2×), so the
desktop UI and the pedalboard look the same.

## Layout

```
src/fullbore.dsp        the circuit model (Faust)
src/fullbore.cc         generated by dsp2cc from the .dsp (checked in)
src/fullbore_tf.lib     generated by tools/gen_tf.py (checked in)
src/fullbore.h          port order
plugins/Fullbore/       DPF wrapper, cairo UI, artwork, presets, brand
presets/fullbore.json   preset data (make presets)
tests/                  LV2 harness, CLAP check, UI test, modgui check
tools/                  gen_tf.py, gen_presets.py, gen_brand.py, render_modgui
```

The maker line "dataforte" is the Bitcount Grid Double wordmark baked into
`plugins/Fullbore/BrandPath.hpp` (SIL OFL, `fonts/`).

## Licence

GPL-2.0-or-later. The Full-Drive name and any other trademarks belong to
their owners; they are used here only to identify the emulated circuit.
