#pragma once

#include <JuceHeader.h>

class ThreeBandEQ
{
public:
    ThreeBandEQ();
    ~ThreeBandEQ();

    void prepare(double sampleRate, int samplesPerBlock, int numChannels);

    void process(juce::AudioBuffer<float>& buffer);

    void setLowGain(float gainDB);

    void setMidGain(float gainDB);

    void setHighGain(float gainDB);

    void reset();

private:
    // DSP processing chain for each band
    using Filter = juce::dsp::IIR::Filter<float>;
    using FilterCoefs = juce::dsp::IIR::Coefficients<float>;

    juce::dsp::ProcessorChain<Filter, Filter, Filter> lowShelf;
    juce::dsp::ProcessorChain<Filter, Filter, Filter> midPeak;
    juce::dsp::ProcessorChain<Filter, Filter, Filter> highShelf;

    // Current gain values
    float currentLowGain;
    float currentMidGain;
    float currentHighGain;

    // Sample rate
    double sampleRate;

    // Update filter coefficients
    void updateLowShelf();
    void updateMidPeak();
    void updateHighShelf();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ThreeBandEQ)
};