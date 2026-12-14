#include "LibraryManager.h"

LibraryManager::LibraryManager(juce::AudioFormatManager& fmt)
    : formatManager(fmt)
{
    load();
}

LibraryManager::~LibraryManager()
{
    save();
}

int LibraryManager::addFiles(const juce::Array<juce::File>& files)
{
    int added = 0;

    for (const auto& file : files)
    {
        if (!isValidAudioFile(file))
            continue;

        // Check for duplicates by path
        bool exists = false;
        for (const auto& t : tracks)
        {
            if (t.filePath == file.getFullPathName())
            {
                exists = true;
                break;
            }
        }

        if (!exists)
        {
            tracks.push_back(Track(file, formatManager));
            ++added;
        }
    }

    if (added > 0)
        save();

    return added;
}

void LibraryManager::removeTrack(const juce::String& filePath)
{
    tracks.erase(
        std::remove_if(tracks.begin(), tracks.end(),
                       [&filePath](const Track& t) { return t.filePath == filePath; }),
        tracks.end()
    );

    save();
}

void LibraryManager::updateBPM(const juce::String& filePath, double bpm)
{
    for (auto& t : tracks)
    {
        if (t.filePath == filePath)
        {
            t.bpm = bpm;
            break;
        }
    }

    save();
}

std::vector<Track> LibraryManager::search(const juce::String& query) const
{
    if (query.isEmpty())
        return tracks;

    std::vector<Track> results;
    for (const auto& t : tracks)
    {
        if (t.fileName.containsIgnoreCase(query))
            results.push_back(t);
    }

    return results;
}

bool LibraryManager::save()
{
    juce::File libraryFile(getLibraryFilePath());

    // CSV: filepath,filename,duration,bpm
    juce::String csv = "filepath,filename,duration,bpm\n";

    for (const auto& t : tracks)
    {
        // Wrap fields in quotes so commas in paths don't break parsing
        csv += "\"" + t.filePath  + "\",";
        csv += "\"" + t.fileName  + "\",";
        csv += juce::String(t.duration) + ",";
        csv += juce::String(t.bpm) + "\n";
    }

    if (libraryFile.replaceWithText(csv))
    {
        DBG("LibraryManager: saved " + juce::String(tracks.size()) + " tracks");
        return true;
    }

    DBG("LibraryManager: save FAILED");
    return false;
}

bool LibraryManager::load()
{
    juce::File libraryFile(getLibraryFilePath());

    if (!libraryFile.existsAsFile())
    {
        DBG("LibraryManager: no library file found");
        return false;
    }

    juce::String content = libraryFile.loadFileAsString();
    juce::StringArray lines = juce::StringArray::fromLines(content);

    tracks.clear();

    // Skip header (line 0)
    for (int i = 1; i < lines.size(); ++i)
    {
        juce::String line = lines[i].trim();
        if (line.isEmpty()) continue;

        // Parse quoted CSV fields
        juce::StringArray tokens;
        tokens.addTokens(line, ",", "\"");

        // Remove surrounding whitespace from each token
        for (auto& tok : tokens)
        tok = tok.trim().removeCharacters("\"");

        if (tokens.size() < 4) continue;

        juce::String filePath = tokens[0];
        juce::String fileName = tokens[1];
        double       duration = tokens[2].getDoubleValue();
        double       bpm      = tokens[3].getDoubleValue();

        juce::File audioFile(filePath);
        if (!audioFile.existsAsFile())
        {
            DBG("LibraryManager: skipping missing file " + filePath);
            continue;
        }

        tracks.push_back(Track(filePath, fileName, duration, bpm));
    }

    DBG("LibraryManager: loaded " + juce::String(tracks.size()) + " tracks");
    return true;
}

juce::String LibraryManager::getLibraryFilePath() const
{
    return juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                      .getChildFile("OtodecksLibrary.csv")
                      .getFullPathName();
}

bool LibraryManager::isValidAudioFile(const juce::File& file) const
{
    juce::String ext = file.getFileExtension().toLowerCase();
    return ext == ".wav"  || ext == ".mp3"  ||
           ext == ".aiff" || ext == ".flac" ||
           ext == ".ogg";
}
