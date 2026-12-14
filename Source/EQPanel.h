#pragma once

#include <JuceHeader.h>

class DJAudioPlayer;
class EQManager;

/**
 * EQPanel: Three-band rotary EQ (Low / Mid / High) with Reset button.
 * Owns its own slider callbacks and delegates persistence to EQManager.
 */
class EQPanel : public juce::Component,
                public juce::Slider::Listener,
                public juce::Button::Listener
{
public:
    EQPanel(DJAudioPlayer* player, EQManager& eqMgr);
    ~EQPanel() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    void sliderValueChanged(juce::Slider* slider) override;
    void buttonClicked(juce::Button* button) override;

    // Called by DeckGUI after a new track is loaded
    void loadEQForTrack(const juce::String& trackPath);

    // Resets all bands to 0 dB
    void resetEQ();

private:
    DJAudioPlayer* djPlayer;
    EQManager&     eqManager;

    juce::Slider lowEQSlider;
    juce::Label  lowEQLabel;

    juce::Slider midEQSlider;
    juce::Label  midEQLabel;

    juce::Slider highEQSlider;
    juce::Label  highEQLabel;

    juce::TextButton resetEQButton { "RESET EQ" };

    // Saves current slider state for the active track
    void saveEQ(const juce::String& trackPath);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EQPanel)
};
