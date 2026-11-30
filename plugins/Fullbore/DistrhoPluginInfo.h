/*
 * Fullbore - Fulltone Full-Drive 2 MOSFET (2009, with a 2007 era switch)
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef DISTRHO_PLUGIN_INFO_H_INCLUDED
#define DISTRHO_PLUGIN_INFO_H_INCLUDED

#define DISTRHO_PLUGIN_BRAND   "Dataforte"
#define DISTRHO_PLUGIN_NAME    "Fullbore"
#define DISTRHO_PLUGIN_URI     "http://dataforte.net/plugins/fullbore"
#define DISTRHO_PLUGIN_CLAP_ID "net.dataforte.fullbore"

#define DISTRHO_PLUGIN_BRAND_ID  Dfte
#define DISTRHO_PLUGIN_UNIQUE_ID Dfbr

#define DISTRHO_PLUGIN_HAS_UI          1
#define DISTRHO_PLUGIN_IS_RT_SAFE      1
#define DISTRHO_PLUGIN_NUM_INPUTS      1
#define DISTRHO_PLUGIN_NUM_OUTPUTS     1
#define DISTRHO_PLUGIN_WANT_PROGRAMS   1

// static modgui shipped in modgui/ (rendered from Artwork.hpp), not DPF's
// generated one; this only adds the manifest reference to modgui.ttl
#define DISTRHO_PLUGIN_USES_MODGUI        1
#define DISTRHO_PLUGIN_USES_CUSTOM_MODGUI 1

#define DISTRHO_PLUGIN_LV2_CATEGORY    "lv2:DistortionPlugin"
#define DISTRHO_PLUGIN_VST3_CATEGORIES "Fx|Distortion|Mono"
#define DISTRHO_PLUGIN_CLAP_FEATURES   "audio-effect", "distortion", "mono"

#define DISTRHO_UI_USE_CAIRO       1
#define DISTRHO_UI_USER_RESIZABLE  1
#define DISTRHO_UI_DEFAULT_WIDTH   280
#define DISTRHO_UI_DEFAULT_HEIGHT  400

// Parameter order matches PortIndex in src/fullbore.h (the faust-
// generated DSP binds its controls by that enum); bypass is ours.
enum Parameters {
    kParamVolume,
    kParamDrive,
    kParamTone,
    kParamBoost,
    kParamBoostOn,
    kParamClip,
    kParamMode,
    kParamEra,
    kParamBypass,
    kParamCount
};

#endif // DISTRHO_PLUGIN_INFO_H_INCLUDED
