/*
 * Fullbore - pedal artwork, drawn with cairo.
 *
 * Shared by the scalable plugin UI (UIFullbore.cpp) and by the modgui
 * renderer (tools/render_modgui.cpp), so the desktop GUI and the modgui
 * look the same. Everything is drawn in a fixed design space of
 * W x H units; callers scale the cairo context.
 *
 * The layout recalls the Full-Drive 2's big blue folded-steel box: four
 * knobs in a row, the two mini toggles and the two footswitches with
 * their LEDs. The paint job, lettering and the third (ERA) toggle are
 * ours; no manufacturer trade dress is reproduced.
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <cairo.h>
#include <cmath>
#include <cstdio>

#include "BrandPath.hpp"

namespace fbo_art {

constexpr double W = 280.0;
constexpr double H = 400.0;

// ---- palette ---------------------------------------------------------
struct RGB { double r, g, b; };
constexpr RGB kBodyTop    { 0.120, 0.290, 0.520 };
constexpr RGB kBodyBottom { 0.045, 0.135, 0.290 };
constexpr RGB kSeam       { 0.020, 0.060, 0.150 };
constexpr RGB kCream      { 0.960, 0.930, 0.850 };
constexpr RGB kDim        { 0.780, 0.760, 0.690 };
constexpr RGB kInk        { 0.050, 0.060, 0.080 };

// ---- control layout --------------------------------------------------
enum Kind { kKnob, kToggle, kFoot };

struct Control {
    int    param;      // DPF parameter index
    Kind   kind;
    double x, y;       // centre
    double r;          // hit radius (knobs, footswitches)
    double w, h;       // hit box (toggles), centred on x, y
};

// parameter indices (mirrors DistrhoPluginInfo.h)
enum { P_VOLUME, P_DRIVE, P_TONE, P_BOOST,
       P_BOOSTON, P_CLIP, P_MODE, P_ERA, P_BYPASS, P_COUNT };

// Positions are snapped so that every modgui element (centre minus half
// its film box) lands on a whole CSS pixel (1.25 design units): browsers
// place backgrounds at fractional offsets with sub-pixel blur otherwise.
// tools/render_modgui.cpp refuses to generate fractional positions.
constexpr double KNOB_R = 26.0;
constexpr double KNOB_Y = 150.0;
constexpr double KX[4]  = { 50.0, 110.0, 170.0, 230.0 };

constexpr double TOG_Y  = 240.0;
constexpr double TX[3]  = { 62.5, 140.0, 217.5 };
constexpr double TOG_W  = 40.0, TOG_H  = 40.0;

constexpr double LED_Y  = 297.5;
constexpr double FOOT_Y = 332.5;
constexpr double FX[2]  = { 80.0, 200.0 };

constexpr Control kControls[] = {
    { P_BOOST,   kKnob,   KX[0], KNOB_Y, KNOB_R, 0, 0 },
    { P_DRIVE,   kKnob,   KX[1], KNOB_Y, KNOB_R, 0, 0 },
    { P_TONE,    kKnob,   KX[2], KNOB_Y, KNOB_R, 0, 0 },
    { P_VOLUME,  kKnob,   KX[3], KNOB_Y, KNOB_R, 0, 0 },
    { P_CLIP,    kToggle, TX[0], TOG_Y, 0, TOG_W, TOG_H },
    { P_MODE,    kToggle, TX[1], TOG_Y, 0, TOG_W, TOG_H },
    { P_ERA,     kToggle, TX[2], TOG_Y, 0, TOG_W, TOG_H },
    { P_BYPASS,  kFoot,   FX[0], FOOT_Y, 21.0, 0, 0 },
    { P_BOOSTON, kFoot,   FX[1], FOOT_Y, 21.0, 0, 0 },
};

struct State {
    float value[P_COUNT] = { 5.0f, 4.0f, 5.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f };
};

// ---- helpers ---------------------------------------------------------
inline void set(cairo_t* cr, const RGB& c, double a = 1.0)
{
    cairo_set_source_rgba(cr, c.r, c.g, c.b, a);
}

inline void rounded_rect(cairo_t* cr, double x, double y, double w, double h, double r)
{
    cairo_new_sub_path(cr);
    cairo_arc(cr, x + w - r, y + r, r, -M_PI / 2, 0);
    cairo_arc(cr, x + w - r, y + h - r, r, 0, M_PI / 2);
    cairo_arc(cr, x + r, y + h - r, r, M_PI / 2, M_PI);
    cairo_arc(cr, x + r, y + r, r, M_PI, 3 * M_PI / 2);
    cairo_close_path(cr);
}

enum Align { kLeft, kCenter, kRight };

// Text with its baseline at y; squeezed horizontally if wider than maxw.
inline void text(cairo_t* cr, const char* s, double x, double y, double size,
                 const RGB& c, Align align = kCenter, bool bold = true,
                 bool italic = false, const char* family = "DejaVu Sans",
                 double maxw = 0.0, double spacing = 0.0)
{
    cairo_save(cr);
    cairo_select_font_face(cr, family,
                           italic ? CAIRO_FONT_SLANT_OBLIQUE : CAIRO_FONT_SLANT_NORMAL,
                           bold ? CAIRO_FONT_WEIGHT_BOLD : CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, size);
    cairo_text_extents_t e;
    cairo_text_extents(cr, s, &e);
    const double sx = (maxw > 0.0 && e.x_advance > maxw) ? maxw / e.x_advance : 1.0;
    const double w = e.x_advance * sx;
    double x0 = x;
    if (align == kCenter) x0 = x - w / 2;
    else if (align == kRight) x0 = x - w;
    cairo_translate(cr, x0, y);
    cairo_scale(cr, sx, 1.0);
    cairo_move_to(cr, 0, 0);
    set(cr, c);
    if (spacing > 0.0) {
        const double adv = spacing / sx;
        for (const char* p = s; *p; ++p) {
            char b[2] = { *p, 0 };
            cairo_show_text(cr, b);
            cairo_rel_move_to(cr, adv, 0);
        }
    } else {
        cairo_show_text(cr, s);
    }
    cairo_restore(cr);
    cairo_new_path(cr);
}

// 0..1 -> angle (radians, cairo convention), 7 o'clock .. 5 o'clock
inline double knob_angle(double norm)
{
    const double deg = -150.0 + 300.0 * norm;
    return (deg - 90.0) * M_PI / 180.0;
}

inline cairo_pattern_t* body_gradient()
{
    cairo_pattern_t* g = cairo_pattern_create_linear(0, 0, 0, H);
    cairo_pattern_add_color_stop_rgb(g, 0, kBodyTop.r, kBodyTop.g, kBodyTop.b);
    cairo_pattern_add_color_stop_rgb(g, 1, kBodyBottom.r, kBodyBottom.g, kBodyBottom.b);
    return g;
}

// ---- parts -----------------------------------------------------------

// Ivory knob with a black pointer, lit from top left.
inline void cream_knob(cairo_t* cr, double cx, double cy, double r, double norm)
{
    const double a = knob_angle(norm);
    cairo_new_path(cr);

    cairo_pattern_t* sh = cairo_pattern_create_radial(cx + r * 0.1, cy + r * 0.16, r * 0.75,
                                                      cx + r * 0.1, cy + r * 0.16, r * 1.28);
    cairo_pattern_add_color_stop_rgba(sh, 0, 0, 0, 0, 0.50);
    cairo_pattern_add_color_stop_rgba(sh, 1, 0, 0, 0, 0.0);
    cairo_arc(cr, cx + r * 0.1, cy + r * 0.16, r * 1.28, 0, 2 * M_PI);
    cairo_set_source(cr, sh);
    cairo_fill(cr);
    cairo_pattern_destroy(sh);

    // knurled skirt (rotates with the knob)
    const int lobes = 16, steps = 240;
    for (int i = 0; i <= steps; ++i) {
        const double t = i * 2 * M_PI / steps;
        const double rr = r * (0.955 + 0.045 * cos(lobes * (t - a)));
        if (i == 0) cairo_move_to(cr, cx + rr * cos(t), cy + rr * sin(t));
        else        cairo_line_to(cr, cx + rr * cos(t), cy + rr * sin(t));
    }
    cairo_close_path(cr);
    cairo_pattern_t* sk = cairo_pattern_create_linear(cx - r, cy - r, cx + r, cy + r);
    cairo_pattern_add_color_stop_rgb(sk, 0, 0.90, 0.86, 0.76);
    cairo_pattern_add_color_stop_rgb(sk, 0.55, 0.72, 0.67, 0.57);
    cairo_pattern_add_color_stop_rgb(sk, 1, 0.44, 0.40, 0.33);
    cairo_set_source(cr, sk);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(sk);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.75);
    cairo_set_line_width(cr, r * 0.035);
    cairo_stroke(cr);

    // top face
    cairo_pattern_t* f = cairo_pattern_create_radial(cx - r * 0.3, cy - r * 0.35, r * 0.05,
                                                     cx, cy, r * 0.8);
    cairo_pattern_add_color_stop_rgb(f, 0, 0.995, 0.975, 0.925);
    cairo_pattern_add_color_stop_rgb(f, 0.6, 0.93, 0.90, 0.82);
    cairo_pattern_add_color_stop_rgb(f, 1, 0.74, 0.70, 0.60);
    cairo_arc(cr, cx, cy, r * 0.74, 0, 2 * M_PI);
    cairo_set_source(cr, f);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(f);
    cairo_set_source_rgba(cr, 0.35, 0.30, 0.22, 0.45);
    cairo_set_line_width(cr, r * 0.022);
    cairo_stroke(cr);

    // black pointer line
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_width(cr, r * 0.085);
    cairo_set_source_rgba(cr, 0.09, 0.08, 0.07, 0.95);
    cairo_move_to(cr, cx + r * 0.10 * cos(a), cy + r * 0.10 * sin(a));
    cairo_line_to(cr, cx + r * 0.84 * cos(a), cy + r * 0.84 * sin(a));
    cairo_stroke(cr);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
}

// Miniature toggle seen from above: a chrome bushing with a black bat
// that leans towards the selected position (left, centre, right).
inline void mini_toggle(cairo_t* cr, double cx, double cy, int pos, int npos)
{
    const double rn = 9.5;
    cairo_new_path(cr);
    for (int i = 0; i < 6; ++i) {
        const double t = M_PI / 6 + i * M_PI / 3;
        if (i == 0) cairo_move_to(cr, cx + rn * cos(t), cy + rn * sin(t));
        else        cairo_line_to(cr, cx + rn * cos(t), cy + rn * sin(t));
    }
    cairo_close_path(cr);
    cairo_pattern_t* g = cairo_pattern_create_linear(cx - rn, cy - rn, cx + rn, cy + rn);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.95, 0.95, 0.93);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.38, 0.38, 0.37);
    cairo_set_source(cr, g);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(g);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.65);
    cairo_set_line_width(cr, 0.7);
    cairo_stroke(cr);

    // bushing hole
    cairo_pattern_t* h = cairo_pattern_create_radial(cx - 1, cy - 1.5, 0.5, cx, cy, 6.0);
    cairo_pattern_add_color_stop_rgb(h, 0, 0.30, 0.31, 0.32);
    cairo_pattern_add_color_stop_rgb(h, 1, 0.05, 0.05, 0.055);
    cairo_arc(cr, cx, cy, 5.6, 0, 2 * M_PI);
    cairo_set_source(cr, h);
    cairo_fill(cr);
    cairo_pattern_destroy(h);

    // lever: leans to the selected position
    const double frac = npos > 1 ? (double)pos / (double)(npos - 1) : 0.5;
    const double ang = (frac - 0.5) * 44.0 * M_PI / 180.0;
    cairo_save(cr);
    cairo_translate(cr, cx, cy);
    cairo_rotate(cr, ang);

    // shadow of the bat
    cairo_new_path(cr);
    rounded_rect(cr, -2.2 + 1.2, 1.0 + 1.2, 4.4, 15.0, 2.0);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.45);
    cairo_fill(cr);

    // chrome bat
    cairo_new_path(cr);
    rounded_rect(cr, -2.2, 1.0, 4.4, 15.0, 2.0);
    cairo_pattern_t* l = cairo_pattern_create_linear(-2.2, 0, 2.2, 0);
    cairo_pattern_add_color_stop_rgb(l, 0, 0.30, 0.31, 0.32);
    cairo_pattern_add_color_stop_rgb(l, 0.42, 0.86, 0.87, 0.88);
    cairo_pattern_add_color_stop_rgb(l, 1, 0.28, 0.29, 0.30);
    cairo_set_source(cr, l);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(l);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.55);
    cairo_set_line_width(cr, 0.5);
    cairo_stroke(cr);
    // black tip
    cairo_new_path(cr);
    cairo_arc(cr, 0, 16.0, 2.2, 0, 2 * M_PI);
    cairo_set_source_rgb(cr, 0.06, 0.06, 0.065);
    cairo_fill(cr);
    cairo_restore(cr);
}

// Stomp switch: chrome hex nut, threaded collar and plunger.
inline void footswitch(cairo_t* cr, double cx, double cy)
{
    const double rn = 19.0;
    cairo_new_path(cr);
    for (int i = 0; i < 6; ++i) {
        const double t = M_PI / 6 + i * M_PI / 3;
        if (i == 0) cairo_move_to(cr, cx + rn * cos(t), cy + rn * sin(t));
        else        cairo_line_to(cr, cx + rn * cos(t), cy + rn * sin(t));
    }
    cairo_close_path(cr);
    cairo_pattern_t* g = cairo_pattern_create_linear(cx - rn, cy - rn, cx + rn, cy + rn);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.94, 0.94, 0.92);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.40, 0.40, 0.39);
    cairo_set_source(cr, g);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(g);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.6);
    cairo_set_line_width(cr, 0.8);
    cairo_stroke(cr);
    cairo_arc(cr, cx, cy, 13.5, 0, 2 * M_PI);
    cairo_set_source_rgb(cr, 0.56, 0.56, 0.55);
    cairo_fill(cr);
    cairo_pattern_t* p = cairo_pattern_create_radial(cx - 3, cy - 4, 1, cx, cy, 10);
    cairo_pattern_add_color_stop_rgb(p, 0, 1.0, 1.0, 1.0);
    cairo_pattern_add_color_stop_rgb(p, 0.5, 0.80, 0.80, 0.79);
    cairo_pattern_add_color_stop_rgb(p, 1, 0.45, 0.45, 0.44);
    cairo_arc(cr, cx, cy, 9.5, 0, 2 * M_PI);
    cairo_set_source(cr, p);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(p);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.5);
    cairo_stroke(cr);
}

inline void led(cairo_t* cr, double cx, double cy, bool lit)
{
    cairo_new_path(cr);
    cairo_arc(cr, cx, cy, 5.5, 0, 2 * M_PI);
    cairo_set_source_rgb(cr, 0.22, 0.22, 0.22);
    cairo_fill(cr);
    if (lit) {
        cairo_pattern_t* glow = cairo_pattern_create_radial(cx, cy, 2, cx, cy, 14);
        cairo_pattern_add_color_stop_rgba(glow, 0, 1.0, 0.18, 0.10, 0.60);
        cairo_pattern_add_color_stop_rgba(glow, 1, 1.0, 0.18, 0.10, 0.0);
        cairo_arc(cr, cx, cy, 14, 0, 2 * M_PI);
        cairo_set_source(cr, glow);
        cairo_fill(cr);
    }
    cairo_pattern_t* g = cairo_pattern_create_radial(cx - 1.2, cy - 1.4, 0.5, cx, cy, 4.4);
    if (lit) {
        cairo_pattern_add_color_stop_rgb(g, 0, 1.0, 0.86, 0.80);
        cairo_pattern_add_color_stop_rgb(g, 0.4, 1.0, 0.20, 0.10);
        cairo_pattern_add_color_stop_rgb(g, 1, 0.62, 0.03, 0.02);
    } else {
        cairo_pattern_add_color_stop_rgb(g, 0, 0.50, 0.24, 0.21);
        cairo_pattern_add_color_stop_rgb(g, 1, 0.20, 0.03, 0.02);
    }
    cairo_arc(cr, cx, cy, 4.4, 0, 2 * M_PI);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
}

inline void screw(cairo_t* cr, double x, double y)
{
    cairo_pattern_t* g = cairo_pattern_create_radial(x - 1, y - 1, 0.5, x, y, 4.2);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.82, 0.82, 0.80);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.32, 0.32, 0.31);
    cairo_new_path(cr);
    cairo_arc(cr, x, y, 4.0, 0, 2 * M_PI);
    cairo_set_source(cr, g);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(g);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.6);
    cairo_set_line_width(cr, 0.6);
    cairo_stroke(cr);
    cairo_set_line_width(cr, 1.0);
    cairo_set_source_rgba(cr, 0.10, 0.10, 0.10, 0.85);
    cairo_move_to(cr, x - 2.4, y - 0.8);
    cairo_line_to(cr, x + 2.4, y + 0.8);
    cairo_stroke(cr);
}

// Cream name with a hairline rule and the function line.
inline void logo(cairo_t* cr)
{
    text(cr, "FULLBORE", W / 2, 52, 33, kCream, kCenter, true, false, "DejaVu Serif", W - 60);
    set(cr, kCream, 0.80);
    cairo_set_line_width(cr, 1.0);
    cairo_move_to(cr, 66, 62.5);
    cairo_line_to(cr, W - 66, 62.5);
    cairo_stroke(cr);
    text(cr, "OVERDRIVE", W / 2, 78, 10.5, kCream, kCenter, false, false,
         "DejaVu Sans", W - 90, 2.4);
}

// ---- layers ----------------------------------------------------------
enum Layer {
    kLayerBody   = 1 << 0,   // box, print, LED rings, footswitches, screws
    kLayerKnobs  = 1 << 1,
    kLayerToggles= 1 << 2,
    kLayerLeds   = 1 << 3,
    kLayerAll    = 0xff
};

inline double norm(const State& s, int p)
{
    if (p == P_VOLUME || p == P_DRIVE || p == P_TONE || p == P_BOOST)
        return s.value[p] / 10.0;
    return 0.0;
}

constexpr const char* kKnobNames[4] = { "BOOST", "DRIVE", "TONE", "VOLUME" };
constexpr int kKnobParam[4] = { P_BOOST, P_DRIVE, P_TONE, P_VOLUME };

// Toggle legends: name above, position names below.
struct TogglePrint {
    const char* name;
    int         param;
    int         npos;
    const char* labels[3];
};

constexpr TogglePrint kToggles[3] = {
    { "CLIP", P_CLIP, 2, { "STD", "MOSFET", nullptr } },
    { "MODE", P_MODE, 3, { "CUT", "VINT", "FLAT" } },
    { "ERA",  P_ERA,  2, { "2007", "2009", nullptr } },
};

inline void draw(cairo_t* cr, const State& s, unsigned layers = kLayerAll)
{
    if (layers & kLayerBody) {
        // folded steel case
        cairo_new_path(cr);
        cairo_pattern_t* g = body_gradient();
        rounded_rect(cr, 1, 1, W - 2, H - 2, 11);
        cairo_set_source(cr, g);
        cairo_fill_preserve(cr);
        cairo_pattern_destroy(g);
        cairo_set_source_rgba(cr, 0, 0, 0, 0.7);
        cairo_set_line_width(cr, 1.5);
        cairo_stroke(cr);

        // top highlight
        cairo_pattern_t* hl = cairo_pattern_create_linear(0, 0, 0, 80);
        cairo_pattern_add_color_stop_rgba(hl, 0, 1, 1, 1, 0.14);
        cairo_pattern_add_color_stop_rgba(hl, 1, 1, 1, 1, 0.0);
        rounded_rect(cr, 2, 2, W - 4, 80, 10);
        cairo_set_source(cr, hl);
        cairo_fill(cr);
        cairo_pattern_destroy(hl);

        // folded lip and bottom seam
        rounded_rect(cr, 8.5, 8.5, W - 17, H - 17, 7);
        set(cr, kSeam, 0.9);
        cairo_set_line_width(cr, 1.6);
        cairo_stroke(cr);
        cairo_pattern_t* lip = cairo_pattern_create_linear(0, H - 46, 0, H);
        cairo_pattern_add_color_stop_rgba(lip, 0, 0, 0, 0, 0.0);
        cairo_pattern_add_color_stop_rgba(lip, 1, 0, 0, 0, 0.38);
        rounded_rect(cr, 1, H - 48, W - 2, 47, 10);
        cairo_set_source(cr, lip);
        cairo_fill(cr);
        cairo_pattern_destroy(lip);
        cairo_set_source_rgba(cr, 0.62, 0.72, 0.88, 0.20);
        cairo_set_line_width(cr, 1.0);
        cairo_move_to(cr, 16, H - 34);
        cairo_line_to(cr, W - 16, H - 34);
        cairo_stroke(cr);

        logo(cr);

        // knob legends
        for (int i = 0; i < 4; ++i) {
            text(cr, kKnobNames[i], KX[i], KNOB_Y + KNOB_R + 19, 11.5, kCream,
                 kCenter, true, false, "DejaVu Sans", 52, 0.5);
        }

        // toggle legends
        for (int t = 0; t < 3; ++t) {
            const TogglePrint& tp = kToggles[t];
            text(cr, tp.name, TX[t], TOG_Y - 22, 9.0, kCream, kCenter, true, false,
                 "DejaVu Sans", 0, 1.6);
            // the lever position shows the setting; the labels stay
            // identical in every modgui frame
            for (int i = 0; i < tp.npos; ++i) {
                const double lx = TX[t] + (tp.npos == 2 ? (i ? 16.0 : -16.0)
                                                        : (i - 1) * 22.0);
                text(cr, tp.labels[i], lx, TOG_Y + 25, 7.0, kDim, kCenter, false,
                     false, "DejaVu Sans", 0, 0.6);
            }
        }

        // LED wells
        for (int i = 0; i < 2; ++i) {
            cairo_arc(cr, FX[i], LED_Y, 7.5, 0, 2 * M_PI);
            cairo_set_source_rgba(cr, 0.02, 0.03, 0.05, 0.75);
            cairo_fill(cr);
            cairo_arc(cr, FX[i], LED_Y, 7.5, 0, 2 * M_PI);
            cairo_set_source_rgba(cr, 0.72, 0.78, 0.88, 0.32);
            cairo_set_line_width(cr, 0.9);
            cairo_stroke(cr);
        }

        footswitch(cr, FX[0], FOOT_Y);
        footswitch(cr, FX[1], FOOT_Y);
        text(cr, "ON / OFF", FX[0], FOOT_Y + 30, 8.5, kCream, kCenter, false, false,
             "DejaVu Sans", 0, 1.0);
        text(cr, "BOOST", FX[1], FOOT_Y + 30, 8.5, kCream, kCenter, false, false,
             "DejaVu Sans", 0, 1.0);

        screw(cr, 16, 16);
        screw(cr, W - 16, 16);
        screw(cr, 16, H - 16);
        screw(cr, W - 16, H - 16);

        set(cr, kCream, 0.92);
        fb_brand::draw(cr, W / 2, H - 13, 12.0);
    }

    if (layers & kLayerKnobs) {
        for (int i = 0; i < 4; ++i)
            cream_knob(cr, KX[i], KNOB_Y, KNOB_R, norm(s, kKnobParam[i]));
    }
    if (layers & kLayerToggles) {
        for (int t = 0; t < 3; ++t)
            mini_toggle(cr, TX[t], TOG_Y - 4, (int)std::lround(s.value[kToggles[t].param]),
                        kToggles[t].npos);
    }
    if (layers & kLayerLeds) {
        const bool on = s.value[P_BYPASS] < 0.5f;
        led(cr, FX[0], LED_Y, on);
        led(cr, FX[1], LED_Y, on && s.value[P_BOOSTON] > 0.5f);
    }
}

} // namespace fbo_art
