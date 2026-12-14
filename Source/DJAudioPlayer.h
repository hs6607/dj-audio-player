#pragma once

#include <JuceHeader.h>
#include "ThreeBandEQ.h"

class VUMeter; // forward declare — avoids circular include

class DJAudioPlayer : public juce::AudioSource
{
public:
    DJAudioPlayer(juce::AudioFormatManager& formatManager);
    ~DJAudioPlayer();

    // AudioSource interface
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    // Audio file loading
    void loadURL(juce::URL audioURL);

    // Playback controls
    void start();
    void stop();
    void setPosition(double posInSecs);
    void setPositionRelative(double pos);

    // Audio effects
    void setGain(double gain);
    void setSpeed(double ratio);

    // EQ controls
    void setLowEQ(float gainDB);
    void setMidEQ(float gainDB);
    void setHighEQ(float gainDB);
    void resetEQ();

    // Getters
    double         getPositionRelative();
    double         getLengthInSeconds();
    double         getPosition();
    juce::String   getCurrentTrackPath();

    // VU meter hookup — call once after construction
    void setVUMeter(VUMeter* meter) { vuMeter = meter; }

private:
    juce::AudioFormatManager& formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;
    juce::ResamplingAudioSource resampleSource { &transportSource, false, 2 };

    juce::String currentTrackPath;

    ThreeBandEQ equaliser;

    VUMeter* vuMeter { nullptr }; // non-owning, set from UI thread before audio starts

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DJAudioPlayer)
};
