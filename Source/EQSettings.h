#pragma once

#include <JuceHeader.h>

struct EQSettings
{
    float lowGain;      // Low frequency gain (-24dB to +24dB)
    float midGain;      // Mid frequency gain (-24dB to +24dB)
    float highGain;     // High frequency gain (-24dB to +24dB)

    EQSettings() : lowGain(0.0f), midGain(0.0f), highGain(0.0f) {}

    EQSettings(float low, float mid, float high)
        : lowGain(low), midGain(mid), highGain(high) {
    }

    void reset()
    {
        lowGain = 0.0f;
        midGain = 0.0f;
        highGain = 0.0f;
    }

    bool isNeutral() const
    {
        return std::abs(lowGain) < 0.01f &&
            std::abs(midGain) < 0.01f &&
            std::abs(highGain) < 0.01f;
    }
};

struct TrackEQSettings
{
    juce::String trackPath;         // Full path to the track file
    EQSettings originalEQ;          // Original/default EQ settings
    EQSettings currentEQ;           // Last adjusted EQ settings

    TrackEQSettings() : trackPath("") {}

    TrackEQSettings(const juce::String& path)
        : trackPath(path) {
    }

    void resetToOriginal()
    {
        currentEQ = originalEQ;
    }
};