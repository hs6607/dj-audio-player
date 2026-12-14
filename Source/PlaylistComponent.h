#pragma once

#include <JuceHeader.h>
#include "LibraryManager.h"
#include "DeckGUI.h"
#include "BPMDetector.h"

/**
 * PlaylistComponent: Pure GUI layer over LibraryManager.
 * Handles the table view, search box, and button interactions.
 * All data/persistence logic lives in LibraryManager.
 */
class PlaylistComponent : public juce::Component,
                          public juce::TableListBoxModel,
                          public juce::Button::Listener
{
public:
    PlaylistComponent(DeckGUI*                  deck1,
                      DeckGUI*                  deck2,
                      juce::AudioFormatManager& formatManager);
    ~PlaylistComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    // TableListBoxModel
    int getNumRows() override;
    void paintRowBackground(juce::Graphics& g, int rowNumber,
                            int width, int height, bool rowIsSelected) override;
    void paintCell(juce::Graphics& g, int rowNumber, int columnId,
                   int width, int height, bool rowIsSelected) override;
    juce::Component* refreshComponentForCell(int rowNumber, int columnId,
                                             bool isRowSelected,
                                             juce::Component* existing) override;

    // Button::Listener
    void buttonClicked(juce::Button* button) override;

private:
    // Data layer
    LibraryManager libraryManager;

    // Cached filtered view (rebuilt on every search / data change)
    std::vector<Track> filteredTracks;

    // Deck references
    DeckGUI* deckGUI1;
    DeckGUI* deckGUI2;

    juce::AudioFormatManager& formatManager;

    // GUI components
    juce::TableListBox tableComponent;
    juce::TextButton   addTracksButton   { "Add Tracks"    };
    juce::TextButton   saveLibraryButton { "Save Library"  };
    juce::TextEditor   searchBox;
    juce::Label        searchLabel;

    // File chooser
    std::unique_ptr<juce::FileChooser> fileChooser;

    // BPM detector
    BPMDetector bpmDetector;

    // Helpers
    void rebuildFilteredTracks(const juce::String& query = {});
    void loadTracksToLibrary();
    void loadTrackToDeck(int rowNumber, int deckNumber);
    void deleteTrack(int rowNumber);
    void searchLibrary(const juce::String& text);
    void detectBPMForTrack(const juce::String& filePath);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlaylistComponent)
};
