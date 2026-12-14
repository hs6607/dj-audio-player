#pragma once

#include <JuceHeader.h>

class BPMDetector
{
public:
    BPMDetector();
    ~BPMDetector();

    double detectBPM(const juce::File& audioFile, juce::AudioFormatManager& formatManager);

    float getConfidence() const { return confidence; }

    bool isAnalyzing() const { return analyzing; }

private:

    float calculateAutocorrelation(const float* buffer, int bufferSize, int lag);

    double findBPMFromPeaks(const std::vector<float>& autocorrData, double sampleRate);

    void applyBandPassFilter(juce::AudioBuffer<float>& buffer, double sampleRate);

    float calculateEnergy(const float* buffer, int numSamples);

    float confidence;
    bool analyzing;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BPMDetector)
};