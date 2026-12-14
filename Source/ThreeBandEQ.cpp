#include "ThreeBandEQ.h"

ThreeBandEQ::ThreeBandEQ()
    : currentLowGain(0.0f), currentMidGain(0.0f), currentHighGain(0.0f), sampleRate(44100.0)
{
}

ThreeBandEQ::~ThreeBandEQ()
{
}

void ThreeBandEQ::prepare(double newSampleRate, int samplesPerBlock, int numChannels)
{
    sampleRate = newSampleRate;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = numChannels;

    lowShelf.prepare(spec);
    midPeak.prepare(spec);
    highShelf.prepare(spec);

    // Initialize filters with default settings
    updateLowShelf();
    updateMidPeak();
    updateHighShelf();
}

void ThreeBandEQ::process(juce::AudioBuffer<float>& buffer)
{
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);

    // Process through each EQ band
    lowShelf.process(context);
    midPeak.process(context);
    highShelf.process(context);
}

void ThreeBandEQ::setLowGain(float gainDB)
{
    // Clamp gain to reasonable range
    currentLowGain = juce::jlimit(-24.0f, 24.0f, gainDB);
    updateLowShelf();
}

void ThreeBandEQ::setMidGain(float gainDB)
{
    // Clamp gain to reasonable range
    currentMidGain = juce::jlimit(-24.0f, 24.0f, gainDB);
    updateMidPeak();
}

void ThreeBandEQ::setHighGain(float gainDB)
{
    // Clamp gain to reasonable range
    currentHighGain = juce::jlimit(-24.0f, 24.0f, gainDB);
    updateHighShelf();
}

void ThreeBandEQ::reset()
{
    currentLowGain = 0.0f;
    currentMidGain = 0.0f;
    currentHighGain = 0.0f;

    updateLowShelf();
    updateMidPeak();
    updateHighShelf();
}

void ThreeBandEQ::updateLowShelf()
{
    // Low shelf filter at 200 Hz
    // This affects bass frequencies
    auto coefficients = FilterCoefs::makeLowShelf(
        sampleRate,
        200.0f,              // Cutoff frequency
        0.7f,                // Q factor
        juce::Decibels::decibelsToGain(currentLowGain)
    );

    lowShelf.get<0>().coefficients = coefficients;
    lowShelf.get<1>().coefficients = coefficients;
    lowShelf.get<2>().coefficients = coefficients;
}

void ThreeBandEQ::updateMidPeak()
{
    // Peak filter at 1000 Hz (1 kHz)
    // This affects midrange frequencies
    auto coefficients = FilterCoefs::makePeakFilter(
        sampleRate,
        1000.0f,             // Center frequency
        1.0f,                // Q factor
        juce::Decibels::decibelsToGain(currentMidGain)
    );

    midPeak.get<0>().coefficients = coefficients;
    midPeak.get<1>().coefficients = coefficients;
    midPeak.get<2>().coefficients = coefficients;
}

void ThreeBandEQ::updateHighShelf()
{
    // High shelf filter at 8000 Hz (8 kHz)
    // This affects treble frequencies
    auto coefficients = FilterCoefs::makeHighShelf(
        sampleRate,
        8000.0f,             // Cutoff frequency
        0.7f,                // Q factor
        juce::Decibels::decibelsToGain(currentHighGain)
    );

    highShelf.get<0>().coefficients = coefficients;
    highShelf.get<1>().coefficients = coefficients;
    highShelf.get<2>().coefficients = coefficients;
}