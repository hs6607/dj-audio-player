#pragma once

#include <JuceHeader.h>

struct Track
{
    juce::String filePath;      // Full path to the audio file
    juce::String fileName;      // Display name of the file
    double duration;            // Duration in seconds
    juce::URL fileURL;          // URL for loading the file
    double bpm;                 // Beats Per Minute (0 if not detected)

    Track(juce::File file, juce::AudioFormatManager& formatManager)
    {
        filePath = file.getFullPathName();
        fileName = file.getFileNameWithoutExtension();
        fileURL = juce::URL{ file };
        bpm = 0.0; // Will be detected later

        // Read duration from file
        auto* reader = formatManager.createReaderFor(file);
        if (reader != nullptr)
        {
            duration = reader->lengthInSamples / reader->sampleRate;
            delete reader;
        }
        else
        {
            duration = 0.0;
        }
    }

    Track(juce::String path, juce::String name, double dur, double trackBPM)
        : filePath(path), fileName(name), duration(dur), bpm(trackBPM)
    {
        fileURL = juce::URL{ juce::File{filePath} };
    }

    juce::String getDurationString() const
    {
        int minutes = static_cast<int>(duration) / 60;
        int seconds = static_cast<int>(duration) % 60;
        return juce::String(minutes) + ":" + juce::String(seconds).paddedLeft('0', 2);
    }

    juce::String getBPMString() const
    {
        if (bpm > 0)
            return juce::String(bpm, 1) + " BPM";
        else
            return "---";
    }
};