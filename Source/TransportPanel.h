#pragma once

#include <JuceHeader.h>
#include "WaveformDisplay.h"
#include "VUMeter.h"

class DJAudioPlayer;

class TransportPanel : public juce::Component,
                       public juce::Button::Listener,
                       public juce::Slider::Listener
{
public:
    struct Listener
    {
        virtual ~Listener() = default;
        virtual void transportLoadRequested() = 0;
        virtual void syncBPMRequested()       = 0;
        virtual void resetSpeedRequested()    = 0;
        virtual void resetVolumeRequested() = 0;
    };

    TransportPanel(DJAudioPlayer*             player,
                   juce::AudioFormatManager&  formatManager,
                   juce::AudioThumbnailCache& thumbCache,
                   Listener*                  listener);
    ~TransportPanel() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;
    void setVolSlider(double value);

    // Called by DeckGUI timer every 50 ms
    void timerTick();

    // Called by DeckGUI
    void updateBPMDisplay(double currentBPM, double origBPM = 0.0);
    void setTrackName(const juce::String& name);
    void loadFile(const juce::URL& audioURL);
    void setSpeedSlider(double value);

    VUMeter& getVUMeter() { return vuMeter; }

private:
    DJAudioPlayer* djPlayer;
    Listener*      transportListener;

    WaveformDisplay waveformDisplay;
    VUMeter         vuMeter;

    juce::TextButton playButton     { "PLAY" };
    juce::TextButton stopButton     { "STOP" };
    juce::TextButton loadButton     { "LOAD" };
    juce::TextButton syncButton     { "SYNC" };
    juce::TextButton resetVolButton { "Reset"};
    juce::TextButton resetSpdButton { "Reset"}; 
    juce::Slider volSlider;
    juce::Label  volLabel;

    juce::Slider speedSlider;
    juce::Label  speedLabel;

    juce::Slider posSlider;

    juce::Label bpmLabel;
    juce::Label bpmValueLabel;
    juce::Label originalBPMLabel;
    juce::Label trackNameLabel;
    juce::Label timeLabel;
    
    void updateTimeLabel();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TransportPanel)
};
