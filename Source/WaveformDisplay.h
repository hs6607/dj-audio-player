#pragma once

#include <JuceHeader.h>
#include "DJAudioPlayer.h"

/**
 * WaveformDisplay: Renders an AudioThumbnail waveform with a moving
 * playhead line and a clickable scrub interaction.
 *
 * The owner must call setFile() after loading a track, and call
 * timerTick() from a timer (e.g. DeckGUI's 50ms timer) to animate
 * the playhead.
 */
class WaveformDisplay : public juce::Component,
                        public juce::ChangeListener
{
public:
    WaveformDisplay(juce::AudioFormatManager& formatManager,
                    juce::AudioThumbnailCache& thumbCache,
                    DJAudioPlayer*             player);
    ~WaveformDisplay() override;

    void paint(juce::Graphics& g) override;
    void resized() override;
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;

    // ChangeListener — AudioThumbnail notifies when data is ready
    void changeListenerCallback(juce::ChangeBroadcaster* source) override;

    // Call after loading a new file into the player
    void setFile(const juce::URL& audioURL);

    // Call from DeckGUI timer to repaint the playhead
    void timerTick();

private:
    juce::AudioThumbnail thumbnail;
    DJAudioPlayer*       djPlayer;

    bool fileLoaded { false };

    // Scrub helper — converts an x pixel to a relative position [0,1]
    double xToPosition(float x) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WaveformDisplay)
};
