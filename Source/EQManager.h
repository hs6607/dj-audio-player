#pragma once

#include <JuceHeader.h>
#include "EQSettings.h"
#include <map>

class EQManager
{
public:
    EQManager();
    ~EQManager();

    TrackEQSettings getEQSettings(const juce::String& trackPath);

    void setEQSettings(const juce::String& trackPath, const TrackEQSettings& eqSettings);

    bool saveEQSettings();

    bool loadEQSettings();

    void resetTrackEQ(const juce::String& trackPath);

private:
    std::map<juce::String, TrackEQSettings> eqDatabase;

    juce::String getEQFilePath();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EQManager)
};