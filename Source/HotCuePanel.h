#pragma once

#include <JuceHeader.h>
#include "HotCue.h"
#include "HotCueManager.h"

class DJAudioPlayer;

/**
 * HotCuePanel: 8 hot cue buttons + Clear All button.
 * Click  = trigger (or assign if unset)
 * Shift+Click = assign cue at current position
 * Right-click  = clear individual cue
 */
class HotCuePanel : public juce::Component,
                    public juce::Button::Listener
{
public:
    HotCuePanel(DJAudioPlayer* player, HotCueManager& cueManager);
    ~HotCuePanel() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    void buttonClicked(juce::Button* button) override;
    
    void mouseDown(const juce::MouseEvent& e) override;

    // Called by DeckGUI timer — refreshes button colours/labels
    void refresh();

    // Called after a new track is loaded into the deck
    void loadCuesForTrack(const juce::String& trackPath);

    // Clears all cues for the current track
    void clearAllCues();

private:
    DJAudioPlayer*  djPlayer;
    HotCueManager&  hotCueManager;

    juce::TextButton hotCueButtons[8];
    juce::Label      hotCueLabels[8];
    juce::TextButton clearAllButton { "CLEAR ALL" };

    TrackHotCues currentCues;

    static const juce::Colour cueColors[8];

    void assignCue(int index);
    void triggerCue(int index);
    void clearSingleCue(int index);
    void saveCues();
    void updateButtonAppearance();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HotCuePanel)
};
