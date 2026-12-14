#pragma once

#include <JuceHeader.h>

/**
 * VUMeter: A vertical peak-level meter with peak hold.
 *
 * The audio thread calls pushSamples() with each block.
 * The UI thread reads the level via the repaint timer.
 */
class VUMeter : public juce::Component,
                public juce::Timer
{
public:
    VUMeter();
    ~VUMeter() override;

    void paint(juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

 /** Called from the audio thread to push new samples for level measurement.
 *  Thread-safe via atomic exchange.
 *  @param samples     Pointer to the sample buffer.
 *  @param numSamples  Number of samples in the buffer. */
    void pushSamples(const float* samples, int numSamples);

/** Resets the peak hold indicator to zero. */
    void resetPeak();

private:
    std::atomic<float> currentLevel { 0.0f };
    float              displayLevel  { 0.0f };
    float              peakLevel     { 0.0f };
    int                peakHoldTimer { 0 };

    static constexpr int   kPeakHoldFrames = 60;   // ~3 s at 50 ms tick
    static constexpr float kDecayRate      = 0.92f; // per 50 ms frame

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VUMeter)
};
