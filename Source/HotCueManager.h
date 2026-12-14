#pragma once

#include <JuceHeader.h>
#include "HotCue.h"
#include <map>

class HotCueManager
{
public:
    HotCueManager();
    ~HotCueManager();
    TrackHotCues getHotCues(const juce::String& trackPath);

    void setHotCues(const juce::String& trackPath, const TrackHotCues& hotCues);

    bool saveHotCues();

    bool loadHotCues();

    void clearTrackHotCues(const juce::String& trackPath);

private:
    std::map<juce::String, TrackHotCues> hotCuesDatabase;

    juce::String getHotCuesFilePath();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HotCueManager)
};