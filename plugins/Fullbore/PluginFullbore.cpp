/*
 * Fullbore - Fulltone Full-Drive 2 MOSFET emulation
 * DPF plugin wrapper around the faust-generated DSP class.
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "DistrhoPlugin.hpp"

#include <cstring>
#include <vector>

// Faust/dsp2cc generated DSP (global namespace, binds controls by PortIndex)
#include "../../src/fb_glue.h"
#include "../../src/fullbore.h"
#include "../../src/fullbore.cc"

// Preset table and parameter defaults, generated from presets/fullbore.json
#include "Presets.hpp"

START_NAMESPACE_DISTRHO

// --------------------------------------------------------------------
// Presets come from presets/fullbore.json via Presets.hpp (make presets).
// DPF exports them to LV2 manifest/presets.ttl and to VST3/CLAP.
static_assert(preset_data::kParamCount == static_cast<unsigned>(kParamBypass),
              "presets/fullbore.json parameter list does not match DistrhoPluginInfo.h");

// --------------------------------------------------------------------

class PluginFullbore : public Plugin
{
public:
    PluginFullbore()
        : Plugin(kParamCount, preset_data::kCount, 0),
          fDsp(fullbore::plugin())
    {
        for (uint32_t i = 0; i < kParamBypass; ++i)
            fParams[i] = preset_data::kDefaults.value[i];
        fParams[kParamBypass] = 0.0f;

        for (uint32_t i = 0; i < kParamBypass; ++i)
            fDsp->connect_ports(i, &fParams[i], fDsp);

        fDsp->set_samplerate(static_cast<uint32_t>(getSampleRate()), fDsp);
        fDry.resize(getBufferSize());
        fFadeStep = 1.0f / (0.010f * static_cast<float>(getSampleRate()));
    }

    ~PluginFullbore() override
    {
        if (fDsp->activate_plugin != nullptr)
            fDsp->activate_plugin(false, fDsp);
        fDsp->delete_instance(fDsp);
    }

protected:
    const char* getLabel() const override { return "fullbore"; }
    const char* getDescription() const override
    {
        return "Emulation of the Fulltone Full-Drive 2 MOSFET (2009 revision, with a 2007 "
               "era switch): a JRC4558 Tube Screamer derivative with a selectable 1N4148/"
               "1N4005 or 2N7000 clipper, Comp Cut / Vintage / Flat Mids modes, the "
               "footswitchable boost channel and the Tube Screamer tone stack.";
    }
    const char* getMaker() const override { return "Dataforte"; }
    const char* getHomePage() const override { return "https://github.com/dataforte-audio/fullbore"; }
    const char* getLicense() const override { return "GPL-2.0-or-later"; }
    uint32_t getVersion() const override { return d_version(0, 9, 0); }
    int64_t getUniqueId() const override { return d_cconst('D', 'f', 'b', 'r'); }

    void initAudioPort(const bool input, const uint32_t index, AudioPort& port) override
    {
        port.groupId = kPortGroupMono;
        Plugin::initAudioPort(input, index, port);
        // keep the symbols of the pre-DPF plugin: pedalboards store them
        port.symbol = input ? "in" : "out";
        port.name   = input ? "In" : "Out";
    }

    void initParameter(const uint32_t index, Parameter& p) override
    {
        p.hints = kParameterIsAutomatable;
        p.ranges.min = 0.0f;
        p.ranges.max = 10.0f;
        p.ranges.def = 5.0f;

        switch (index)
        {
        case kParamVolume: p.name = "VOLUME"; p.symbol = "volume"; break;
        case kParamDrive:  p.name = "DRIVE";  p.symbol = "drive";  break;
        case kParamTone:   p.name = "TONE";   p.symbol = "tone";   break;
        case kParamBoost:  p.name = "BOOST";  p.symbol = "boost";  break;
        case kParamBoostOn:
            p.hints |= kParameterIsInteger;
            p.name = "BOOST ON"; p.symbol = "booston";
            p.ranges.max = 1.0f;
            p.ranges.def = 0.0f;
            p.description = "The boost footswitch: adds a second gain setting in series with DRIVE.";
            setEnum(p, { "Off", "On" });
            break;
        case kParamClip:
            p.hints |= kParameterIsInteger;
            p.name = "CLIP"; p.symbol = "clip";
            p.ranges.max = 1.0f;
            p.ranges.def = 1.0f;
            p.description = "Clipping pair: silicon diodes or the diode-connected 2N7000s.";
            setEnum(p, { "Standard", "MOSFET" });
            break;
        case kParamMode:
            p.hints |= kParameterIsInteger;
            p.name = "MODE"; p.symbol = "mode";
            p.ranges.max = 2.0f;
            p.ranges.def = 1.0f;
            p.description = "Comp Cut (no diodes), Vintage, or Flat Mids (HF feedback path).";
            setEnum(p, { "Comp Cut", "Vintage", "Flat Mids" });
            break;
        case kParamEra:
            p.hints |= kParameterIsInteger;
            p.name = "ERA"; p.symbol = "era";
            p.ranges.max = 1.0f;
            p.ranges.def = 1.0f;
            p.description = "Circuit revision: 2007 (47n gain leg, Ge in the standard clipper) "
                            "or 2009 (68n, 1N4148).";
            setEnum(p, { "2007", "2009" });
            break;
        case kParamBypass:
            p.initDesignation(kParameterDesignationBypass);
            break;
        }

        if (index < kParamBypass)
            p.ranges.def = preset_data::kDefaults.value[index];
    }

    void initProgramName(const uint32_t index, String& name) override
    {
        if (index < preset_data::kCount)
            name = preset_data::kEntries[index].name;
    }

    void loadProgram(const uint32_t index) override
    {
        if (index >= preset_data::kCount)
            return;
        for (uint32_t i = 0; i < kParamBypass; ++i)
            fParams[i] = preset_data::kEntries[index].value[i];
    }

    float getParameterValue(const uint32_t index) const override
    {
        return index < kParamCount ? fParams[index] : 0.0f;
    }

    void setParameterValue(const uint32_t index, const float value) override
    {
        if (index < kParamCount)
            fParams[index] = value;
    }

    void activate() override
    {
        if (fDsp->activate_plugin != nullptr)
            fDsp->activate_plugin(true, fDsp);
        fWet = fParams[kParamBypass] > 0.5f ? 0.0f : 1.0f;
    }

    void deactivate() override
    {
        if (fDsp->activate_plugin != nullptr)
            fDsp->activate_plugin(false, fDsp);
    }

    void bufferSizeChanged(const uint32_t newBufferSize) override
    {
        fDry.resize(newBufferSize);
    }

    void sampleRateChanged(const double newSampleRate) override
    {
        fDsp->set_samplerate(static_cast<uint32_t>(newSampleRate), fDsp);
        fFadeStep = 1.0f / (0.010f * static_cast<float>(newSampleRate));
    }

    void run(const float** inputs, float** outputs, const uint32_t frames) override
    {
        AVOIDDENORMALS();

        const float* const in = inputs[0];
        float* const out = outputs[0];
        if (frames == 0)
            return;

        const float target = fParams[kParamBypass] > 0.5f ? 0.0f : 1.0f;
        const bool fading = fWet != target;

        // keep the DSP running while bypassed so that re-engaging is seamless
        if (fading || target == 0.0f)
            std::memcpy(fDry.data(), in, sizeof(float) * frames);

        fDsp->mono_audio(static_cast<int>(frames), const_cast<float*>(in), out, fDsp);

        if (!fading && target == 1.0f)
            return;
        if (!fading)
        {
            std::memcpy(out, fDry.data(), sizeof(float) * frames);
            return;
        }
        for (uint32_t i = 0; i < frames; ++i)
        {
            if (fWet < target)
                fWet = std::min(target, fWet + fFadeStep);
            else if (fWet > target)
                fWet = std::max(target, fWet - fFadeStep);
            out[i] = fDry[i] + fWet * (out[i] - fDry[i]);
        }
    }

private:
    PluginLV2* const fDsp;
    float fParams[kParamCount];
    std::vector<float> fDry;
    float fWet = 1.0f;
    float fFadeStep = 0.002f;

    static void setEnum(Parameter& p, std::initializer_list<const char*> labels)
    {
        const uint32_t n = static_cast<uint32_t>(labels.size());
        ParameterEnumerationValue* const values = new ParameterEnumerationValue[n];
        uint32_t i = 0;
        for (const char* label : labels)
        {
            values[i].label = label;
            values[i].value = static_cast<float>(i);
            ++i;
        }
        p.enumValues.count = n;
        p.enumValues.restrictedMode = true;
        p.enumValues.values = values;
    }

    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginFullbore)
};

Plugin* createPlugin()
{
    return new PluginFullbore();
}

END_NAMESPACE_DISTRHO
