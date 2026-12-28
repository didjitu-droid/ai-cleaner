#pragma once

#include <array>

// Shared definitions for the eight cleaning modules and the per-stem presets.
namespace aic
{
    enum Module
    {
        metallic = 0,
        sibilance,
        resonance,
        mud,
        bleed,
        deverb,
        stereo,
        punch,
        numModules
    };

    enum Stem
    {
        vocals = 0,
        drums,
        bass,
        instruments,
        fullMix,
        percussion,   // added in 1.2 (kept last so saved projects keep their stem)
        numStems
    };

    inline const char* moduleParamID (int m)
    {
        static const char* ids[numModules] = { "metallic", "sibilance", "resonance", "mud",
                                               "bleed", "deverb", "stereo", "punch" };
        return ids[m];
    }

    inline const char* moduleName (int m)
    {
        static const char* names[numModules] = { "Metallic Highs", "Sibilance", "Resonance", "Mud",
                                                  "Bleed", "Deverb", "Stereo Fix", "Punch" };
        return names[m];
    }

    // Order of the stem buttons on screen.
    inline int stemDisplayOrder (int i)
    {
        static const int order[numStems] = { vocals, drums, percussion, bass, instruments, fullMix };
        return order[i];
    }

    inline const char* stemName (int s)
    {
        static const char* names[numStems] = { "Vocals", "Drums", "Bass", "Instruments", "Full Mix", "Percussion" };
        return names[s];
    }

    struct StemPreset
    {
        std::array<float, numModules> amounts; // 0..100 (module maximum, scaled by the heart)
        float lowCut;                          // Hz, manual default
        float highCut;                         // Hz, manual default
        float autoLowMin, autoLowMax;          // Hz, range the Auto mode may choose from
        float autoHighMin, autoHighMax;        // Hz
    };

    inline const StemPreset& stemPreset (int s)
    {
        static const StemPreset presets[numStems] = {
            // Bleed starts low or off: on real Suno stems there is very little of it, so it is a tool to
            // reach for when bleed can be heard between the notes.
            //  Metal Sib  Res  Mud Bleed Dev  Ster Punch   low     high     autoLow      autoHigh
            { { 80,  80,  60,  40,  20,  50,  70,   0 },   90.0f, 16000.0f,  60.0f, 160.0f, 12000.0f, 17500.0f }, // Vocals
            { {100,  20,  40,  10,  20,  15,  40,  50 },   30.0f, 17000.0f,  20.0f,  60.0f, 14000.0f, 19500.0f }, // Drums
            { {100,   0,  40,  40,   0,   0, 100,   0 },   30.0f, 12000.0f,  20.0f,  45.0f,  6000.0f, 16000.0f }, // Bass
            { {100,  40,  50,  30,   0,  15,  60,  20 },   50.0f, 16000.0f,  25.0f, 120.0f, 12000.0f, 18000.0f }, // Instruments
            { {100,  50,  50,  30,   0,  20,  50,  20 },   25.0f, 17000.0f,  20.0f,  40.0f, 15000.0f, 19500.0f }, // Full Mix
            { {100,  20,  40,   0,  10,  15,  30,  40 },   40.0f, 18000.0f,  30.0f, 100.0f, 14000.0f, 19500.0f }  // Percussion
        };
        return presets[s];
    }
}
