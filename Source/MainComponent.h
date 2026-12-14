#pragma once

#include <JuceHeader.h>
#include "DJAudioPlayer.h"
#include "DeckGUI.h"
#include "PlaylistComponent.h"
#include "HotCueManager.h"
#include "EQManager.h"

class MainComponent : public juce::AudioAppComponent,
                      public juce::Slider::Listener
{
public:
    MainComponent();
    ~MainComponent() override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    void sliderValueChanged(juce::Slider* slider) override;
    void resetCrossfader();

private:
    juce::AudioFormatManager  formatManager;
    juce::AudioThumbnailCache thumbCache { 100 };

    HotCueManager hotCueManager;
    EQManager     eqManager;

    DJAudioPlayer player1 { formatManager };
    DJAudioPlayer player2 { formatManager };

    DeckGUI deckGUI1 { &player1, formatManager, thumbCache, hotCueManager, eqManager };
    DeckGUI deckGUI2 { &player2, formatManager, thumbCache, hotCueManager, eqManager };

    PlaylistComponent playlistComponent { &deckGUI1, &deckGUI2, formatManager };

    juce::MixerAudioSource mixerSource;

    // Crossfader
    juce::Slider crossfader;
    juce::Label  crossfaderLabel;
    juce::Label  deck1Label;
    juce::Label  deck2Label;

    // Crossfader gain values (set on message thread, read on audio thread via atomics)
    void updateCrossfaderGains(double value);
    
    void centreAndApplyCrossfader();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
