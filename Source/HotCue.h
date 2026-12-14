#pragma once

#include <JuceHeader.h>

struct HotCue
{
    double position;    // Position in seconds
    bool isSet;         // Whether this cue is assigned

    HotCue() : position(0.0), isSet(false) {}

    HotCue(double pos) : position(pos), isSet(true) {}

    juce::String getTimeString() const
    {
        int minutes = static_cast<int>(position) / 60;
        int seconds = static_cast<int>(position) % 60;
        return juce::String(minutes) + ":" + juce::String(seconds).paddedLeft('0', 2);
    }

    void clear()
    {
        position = 0.0;
        isSet = false;
    }
};

struct TrackHotCues
{
    juce::String trackPath;     // Full path to the track file
    HotCue cues[8];             // Array of 8 hot cues

    TrackHotCues() : trackPath("") {}

    TrackHotCues(const juce::String& path) : trackPath(path) {}

    void clearAll()
    {
        for (int i = 0; i < 8; ++i)
        {
            cues[i].clear();
        }
    }

    bool hasAnyCues() const
    {
        for (int i = 0; i < 8; ++i)
        {
            if (cues[i].isSet)
                return true;
        }
        return false;
    }
};