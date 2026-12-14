#pragma once

#include <JuceHeader.h>
#include "Track.h"

/**
 * LibraryManager: Owns the track collection, handles CSV persistence,
 * and provides search/filter logic — completely decoupled from any GUI.
 */
class LibraryManager
{
public:
    LibraryManager(juce::AudioFormatManager& formatManager);
    ~LibraryManager();

    // ---- Track management ----
    // Add files; skips duplicates. Returns number of new tracks added.
    int addFiles(const juce::Array<juce::File>& files);

    // Remove track by its full file path
    void removeTrack(const juce::String& filePath);

    // Update BPM for a track (called from BPM detection thread via MessageManager)
    void updateBPM(const juce::String& filePath, double bpm);

    // ---- Query ----
    const std::vector<Track>& getAllTracks()    const { return tracks; }
    std::vector<Track>        search(const juce::String& query) const;

    // ---- Persistence ----
    bool save();
    bool load();

private:
    juce::AudioFormatManager& formatManager;
    std::vector<Track>        tracks;

    juce::String getLibraryFilePath() const;
    bool isValidAudioFile(const juce::File& file) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LibraryManager)
};
