#pragma once

#include <JuceHeader.h>
#include "DJAudioPlayer.h"
#include "HotCueManager.h"
#include "EQManager.h"
#include "TransportPanel.h"
#include "EQPanel.h"
#include "HotCuePanel.h"
#include "BPMDetector.h"

class DeckGUI : public juce::Component,
                public juce::Timer,
                public TransportPanel::Listener
{
public:
    DeckGUI(DJAudioPlayer*             player,
            juce::AudioFormatManager&  formatManager,
            juce::AudioThumbnailCache& thumbCache,
            HotCueManager&             cueManager,
            EQManager&                 eqMgr);

    ~DeckGUI() override;

    void paint(juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;
    

    // TransportPanel::Listener
    void transportLoadRequested() override;
    void syncBPMRequested()       override;
    void resetSpeedRequested()    override;
    void resetVolumeRequested() override;

    // Called from PlaylistComponent
    void loadFile(juce::URL audioURL);

    // Called from PlaylistComponent BPM callback
    void onBPMDetected(double bpm, double origBPM = 0.0);

    // Link decks for BPM sync
    void setOtherDeck(DeckGUI* other) { otherDeck = other; }

    DJAudioPlayer* getDJPlayer() const { return djPlayer; }

    double getDetectedBPM() const { return detectedBPM; }
    double getOriginalBPM()  const { return originalBPM; }
    
    void setVolSlider(double value) { transportPanel.setVolSlider(value); }
    std::function<void()> onResetVolume;

private:
    DJAudioPlayer*            djPlayer;
    juce::AudioFormatManager& formatManager;

    TransportPanel transportPanel;
    EQPanel        eqPanel;
    HotCuePanel    hotCuePanel;

    DeckGUI*    otherDeck { nullptr };
    BPMDetector bpmDetector;

    void detectBPMAsync(const juce::String& filePath);
    
    double detectedBPM { 0.0 };
    double originalBPM { 0.0 };
    
    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeckGUI)
};
