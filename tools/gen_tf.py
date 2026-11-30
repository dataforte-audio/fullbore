#!/usr/bin/env python3
"""
Generate src/fullbore_tf.lib: Faust transfer functions of the linear stages
of the Fulltone Full-Drive 2 MOSFET, derived by symbolic nodal analysis.

Sources (see README): Bernhard d'Uur's trace of a 2009 unit (SN 13685),
the Madbean "Deadringer 2022" schematic (based on the FD-2 Mos. Ed.), the
drdFX "Emptyness" clone schematic, and DMM readings of a 2004 unit
("FooltoneFooldrive2"). Designators below follow the 2009 trace.

Two stages are solved:

  clipfb  IC1A feedback drive: the linear voltage u across the feedback
          network for a unit input, u = Vin * Yg(s) * Zf(s). The clipper
          (see fullbore.dsp) clamps u.

            N- --R6 22k-- M --R_pre-- Q --R_drive-- O
            N- --C7 (68n/47n) -- R10 4k7 -- Vref          (ground leg)
            N- --51p-- O
            Q  --10n + R15 150k-- O                       (Flat Mids)

          M is the drive node: the boost pot sits between M and Q, so
          R_pre = 0 in Overdrive mode and 1M*pb + 22k in Boost mode
          (the boost stomp shorts it out). The Flat Mids path attaches
          at Q, between R_pre and the drive pot, exactly as traced.
          Flat Mids on/off changes the filter order (the branch adds a
          pole), so it is emitted as two coefficient sets of one filter.

  tone    IC1B: the Tube Screamer tone stage (R9 1k, C7 220n, R10 10k,
          TONE 25k linear, C8 220n, R11 220R, R12 1k).

Pot positions: 0..1 clockwise. The coefficients are polynomials in the
runtime resistances ra (drive pot) and rp (boost path) and the gain-leg
cap c7, so a single fi.iir instance covers every setting.

Usage: tools/gen_tf.py > src/fullbore_tf.lib
       tools/gen_tf.py --check        # response / pole-radius report
"""

import math
import sys

import sympy as sp

s = sp.Symbol("s")
ra, rp, rfm, c7 = sp.symbols("ra rp rfm c7")

k = 1e3
n = 1e-9

# 2009 unit component values (Bernhard d'Uur trace, SN 13685).
R6 = 22 * k          # fixed feedback resistor, N- -> drive node
C51 = 51e-12         # C5, across the gain stage
R10 = 4.7 * k        # R10, gain-leg resistor to Vref
RFM = 150 * k        # R15, Flat Mids series resistor
C17 = 10 * n         # C17, Flat Mids series capacitor
# Tone stage (IC1B)
R9 = 1 * k
CT_IN = 220 * n      # C7
RT_BIAS = 10 * k     # R10 (tone stage)
PT = 25 * k          # TONE, 25k linear
CT_W = 220 * n       # C8
RT_W = 220           # R11
RT_FB = 1 * k        # R12

RMIN = 1.0           # residual wiper resistance


def poly_coeffs(expr):
    """Ascending-power coefficients of a rational expression in s."""
    num, den = sp.fraction(sp.cancel(sp.together(expr)))
    num = sp.Poly(sp.expand(num), s)
    den = sp.Poly(sp.expand(den), s)
    return list(reversed(num.all_coeffs())), list(reversed(den.all_coeffs()))


def stage_clipfb(fm_on):
    """u/Vin = Yg * Zf for the gain stage's feedback network.

    Flat Mids off omits the branch entirely (order 2); on includes C17 in
    series with R15 (order 3)."""
    yg = s * c7 / (1 + s * c7 * R10)
    if fm_on:
        zfm = rfm + 1 / (s * C17)
        zpar = ra * zfm / (ra + zfm)
    else:
        zpar = ra
    zs = R6 + rp + zpar
    zf = 1 / (1 / zs + s * C51)
    B, A = poly_coeffs(yg * zf)
    return ([sp.expand(x.subs(rfm, RFM)) for x in B],
            [sp.expand(x.subs(rfm, RFM)) for x in A])


def stage_tone():
    """IC1B tone stage as a function of the pot position p."""
    p = sp.Symbol("p")
    rl = p * PT + RMIN
    rr = (1 - p) * PT + RMIN
    V = {nd: sp.Symbol("V_" + nd) for nd in ("P", "J", "K", "M", "O")}
    V["gnd"] = 0
    V["in"] = 1
    el = [
        ("R", "in", "P", R9),
        ("C", "P", "gnd", CT_IN),
        ("R", "P", "gnd", RT_BIAS),
        ("R", "P", "J", rl),
        ("R", "J", "M", rr),
        ("C", "J", "K", CT_W),
        ("R", "K", "gnd", RT_W),
        ("R", "M", "O", RT_FB),
    ]
    eqs = []
    for nd in ("P", "J", "K", "M"):
        e = 0
        for kind, a, b, val in el:
            Y = (1 / sp.nsimplify(val)) if kind == "R" else s * sp.nsimplify(val)
            if a == nd:
                e += Y * (V[a] - V[b])
            elif b == nd:
                e += Y * (V[b] - V[a])
        eqs.append(e)
    eqs.append(V["P"] - V["M"])            # ideal op-amp: + input = - input
    sol = sp.solve(eqs, [V[nd] for nd in ("P", "J", "K", "M", "O")], dict=True)[0]
    return poly_coeffs(sol[V["O"]])


def bilinear_matrix(N):
    """M[j][k]: coefficient of z^-j in (1-z^-1)^k (1+z^-1)^(N-k)."""
    M = [[0] * (N + 1) for _ in range(N + 1)]
    for kk in range(N + 1):
        for j in range(N + 1):
            v = 0
            for i in range(kk + 1):
                for l in range(N - kk + 1):
                    if i + l == j:
                        v += ((-1) ** i) * math.comb(kk, i) * math.comb(N - kk, l)
            M[j][kk] = v
    return M


def digital_den(A, fs):
    """Bilinear denominator coefficients (z^-j), a0..aN."""
    N = len(A) - 1
    M = bilinear_matrix(N)
    c = 2.0 * fs
    a = [sum(M[j][kk] * complex(A[kk]) * c ** kk for kk in range(N + 1))
         for j in range(N + 1)]
    return [x / a[0] for x in a]


def check():
    import numpy as np

    cases = []
    for fm_on in (False, True):
        B, A = stage_clipfb(fm_on)
        cases.append((fm_on, B, A))

    def resp(B, A, f, rd, cv, fs=48000.0):
        sv = 2j * np.pi * (2 * fs) * np.tan(np.pi * f / fs) / (2 * np.pi)
        b = [complex(sp.N(sp.expand(x.subs({ra: rd, rp: 0, c7: cv, rfm: RFM})), 17)) for x in B]
        a = [complex(sp.N(sp.expand(x.subs({ra: rd, rp: 0, c7: cv, rfm: RFM})), 17)) for x in A]
        num = sum(bb * sv ** i for i, bb in enumerate(b))
        den = sum(aa * sv ** i for i, aa in enumerate(a))
        return num / den

    print("== gain stage O/Vin (small signal) ==")
    for fm_on, B, A in cases:
        for era, cv in (("2009", 68 * n), ("2007", 47 * n)):
            for rd in (0.0, 250 * k, 500 * k):
                print(" FM %-3s era %s drive %6.0f: " % (fm_on, era, rd), end="")
                for f in (100, 400, 1000, 4000):
                    u = resp(B, A, f, rd, cv)
                    print("%5.0fHz %5.1fdB" % (f, 20 * np.log10(max(abs(1 + u), 1e-9))), end="  ")
                print()

    print("\n== tone stage ==")
    Bt, At = stage_tone()
    p = sp.Symbol("p")
    for pv in (0.0, 0.5, 1.0):
        print(" pos %.2f: " % pv, end="")
        for f in (100, 300, 700, 2000, 6000):
            sv = 2j * np.pi * (2 * 48000.0) * np.tan(np.pi * f / 48000.0) / (2 * np.pi)
            b = [complex(sp.N(sp.expand(x.subs({p: pv})), 17)) for x in Bt]
            a = [complex(sp.N(sp.expand(x.subs({p: pv})), 17)) for x in At]
            H = sum(bb * sv ** i for i, bb in enumerate(b)) / \
                sum(aa * sv ** i for i, aa in enumerate(a))
            print("%5.0fHz %5.1fdB" % (f, 20 * np.log10(max(abs(H), 1e-9))), end="  ")
        print()

    print("\n== digital pole radii (gain stage) ==")
    worst = 0.0
    worst_at = None
    for fm_on, B, A in cases:
        for fs in (44100.0, 48000.0, 96000.0, 192000.0):
            for rd in (0.0, 50 * k, 100 * k, 250 * k, 500 * k):
                for rpp in (0.0, 22 * k, 261 * k, 522 * k, 1022 * k):
                    for cv in (47 * n, 68 * n):
                        av = [complex(sp.N(x.subs({ra: rd, rp: rpp, c7: cv, rfm: RFM}), 17))
                              for x in A]
                        ad = digital_den(av, fs)
                        roots = np.roots(np.array(ad, dtype=complex))
                        r = max((abs(x) for x in roots), default=0.0)
                        if not np.isfinite(r) or r > 1.0 + 1e-9:
                            print("  UNSTABLE fm=%s fs=%g rd=%g rp=%g c7=%g r=%.12f"
                                  % (fm_on, fs, rd, rpp, cv, r))
                        if r > worst:
                            worst, worst_at = r, (fm_on, fs, rd, rpp, cv,
                                                  sorted(float(abs(x)) for x in roots)[-2:])
    print("  worst pole radius %.12f at fm=%s fs=%g rd=%g rp=%g c7=%g (top %s)"
          % (worst, worst_at[0], *worst_at[1:5], ["%.9f" % v for v in worst_at[5]]))

    print("\n== tone stage pole radii ==")
    worst = 0.0
    for fs in (44100.0, 48000.0, 96000.0, 192000.0):
        for pv in (0.0, 0.1, 0.5, 0.9, 1.0):
            av = [complex(sp.N(x.subs({p: pv}), 17)) for x in At]
            ad = digital_den(av, fs)
            roots = np.roots(np.array(ad, dtype=complex))
            worst = max(worst, max(abs(x) for x in roots))
    print("  worst pole radius %.12f" % worst)


def fexpr(e, symbols):
    e = sp.horner(sp.expand(e), *symbols)
    return sp.ccode(sp.N(e, 17))


def digital_coeffs(B, A):
    """Bilinear-transform one stage at its own order; returns z^-j coefficients
    normalised by a0. Padding a lower-order stage's coefficients with zeros is
    exact (it just leaves the extra delay taps unused) -- unlike running the
    bilinear expansion at a higher order, which would add a pole at z = -1."""
    N = max(len(B), len(A)) - 1
    B = list(B) + [sp.Integer(0)] * (N + 1 - len(B))
    A = list(A) + [sp.Integer(0)] * (N + 1 - len(A))
    M = bilinear_matrix(N)
    c = sp.Symbol("c")
    bs, as_ = [], []
    for j in range(N + 1):
        bs.append(sum(M[j][kk] * B[kk] * c ** kk for kk in range(N + 1)))
        as_.append(sum(M[j][kk] * A[kk] * c ** kk for kk in range(N + 1)))
    return bs, as_


def emit(name, args, doc, sets, symbols):
    """sets: list of (selector_value or None, B, A)."""
    dig = [digital_coeffs(B, A) for _, B, A in sets]
    N = max(len(b) for b, a in dig) - 1
    pad = lambda L: list(L) + [sp.Integer(0)] * (N + 1 - len(L))
    dig = [(pad(b), pad(a)) for b, a in dig]
    sel = args[-1] if len(sets) > 1 else None
    out = ["// " + doc,
           "%s(%s) = fi.iir((%s), (%s)) with {" % (
               name, ", ".join(args),
               ", ".join("B%d/A0" % j for j in range(N + 1)),
               ", ".join("A%d/A0" % j for j in range(1, N + 1))),
           "    c = 2.0*ma.SR;"]
    for kk in range(N + 1):
        if len(dig) == 1:
            out.append("    B%d = %s;" % (kk, fexpr(dig[0][0][kk], symbols)))
        else:
            out.append("    B%d = select2(%s, %s, %s);" % (
                kk, sel, fexpr(dig[0][0][kk], symbols), fexpr(dig[1][0][kk], symbols)))
    for kk in range(N + 1):
        if len(dig) == 1:
            out.append("    A%d = %s;" % (kk, fexpr(dig[0][1][kk], symbols)))
        else:
            out.append("    A%d = select2(%s, %s, %s);" % (
                kk, sel, fexpr(dig[0][1][kk], symbols), fexpr(dig[1][1][kk], symbols)))
    out.append("};")
    out.append("")
    return "\n".join(out)


def main():
    if "--check" in sys.argv:
        check()
        return
    hdr = """// GENERATED by tools/gen_tf.py -- do not edit by hand.
//
// Linear stages of the Fulltone Full-Drive 2 MOSFET (2009 trace), solved
// by nodal analysis. The coefficients are polynomials in the runtime
// drive resistance ra, boost-path resistance rp and the gain-leg cap c7,
// so one filter instance covers every setting. The Flat Mids switch
// changes the filter order, so it selects between two coefficient sets.

fi = library("filters.lib");
ma = library("maths.lib");
"""
    parts = [hdr]
    off = (0,) + stage_clipfb(False)
    on = (1,) + stage_clipfb(True)
    parts.append(emit("clipfb", ["ra", "rp", "c7", "fm"],
                      "IC1A feedback drive u/Vin (fm 0 = Flat Mids off, 1 = on)",
                      [off, on], (ra, rp, c7)))
    parts.append(emit("tone", ["p"],
                      "IC1B Tube Screamer tone stage (25k linear pot at position p)",
                      [(None,) + stage_tone()], (sp.Symbol("p"),)))
    sys.stdout.write("\n".join(parts))


if __name__ == "__main__":
    main()
