#pragma once

#ifndef FB_FULLBORE_H
#define FB_FULLBORE_H

#define FBPLUGIN_URI "http://dataforte.net/plugins/fullbore"

// Port order of the faust-generated DSP (dsp2cc binds its controls by
// this enum) and of the plugin's parameters, minus the DPF bypass.
typedef enum
{
  VOLUME,      // 0..10
  DRIVE,       // 0..10
  TONE,        // 0..10
  BOOST,       // 0..10
  BOOSTON,     // 0/1  boost stomp
  CLIP,        // 0 = standard diodes, 1 = MOSFET
  MODE,        // 0 = Comp Cut, 1 = Vintage, 2 = Flat Mids
  ERA,         // 0 = 2007, 1 = 2009
  EFFECTS_OUTPUT,
  EFFECTS_INPUT,
} PortIndex;

#endif // FB_FULLBORE_H
