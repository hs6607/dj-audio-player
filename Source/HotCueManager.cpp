#include "HotCueManager.h"

HotCueManager::HotCueManager()
{
    // Load existing hot cues on startup
    loadHotCues();
}

HotCueManager::~HotCueManager()
{
    // Auto-save hot cues on exit
    saveHotCues();
}

TrackHotCues HotCueManager::getHotCues(const juce::String& trackPath)
{
    auto it = hotCuesDatabase.find(trackPath);
    if (it != hotCuesDatabase.end())
    {
        return it->second;
    }

    // Return empty hot cues if track not found
    return TrackHotCues(trackPath);
}

void HotCueManager::setHotCues(const juce::String& trackPath, const TrackHotCues& hotCues)
{
    hotCuesDatabase[trackPath] = hotCues;

    // Auto-save after setting
    saveHotCues();
}

void HotCueManager::clearTrackHotCues(const juce::String& trackPath)
{
    auto it = hotCuesDatabase.find(trackPath);
    if (it != hotCuesDatabase.end())
    {
        it->second.clearAll();
        saveHotCues();
    }
}

bool HotCueManager::saveHotCues()
{
    juce::String filePath = getHotCuesFilePath();
    juce::File hotCuesFile(filePath);

    // Create CSV format: trackPath,cue0_pos,cue0_set,cue1_pos,cue1_set,...
    juce::String csvContent = "trackPath";

    // Add column headers for 8 cues
    for (int i = 0; i < 8; ++i)
    {
        csvContent += ",cue" + juce::String(i) + "_pos";
        csvContent += ",cue" + juce::String(i) + "_set";
    }
    csvContent += "\n";

    // Write data for each track
    for (const auto& pair : hotCuesDatabase)
    {
        const TrackHotCues& trackCues = pair.second;

        // Only save tracks that have at least one cue set
        if (!trackCues.hasAnyCues())
            continue;

        csvContent += trackCues.trackPath;

        for (int i = 0; i < 8; ++i)
        {
            csvContent += "," + juce::String(trackCues.cues[i].position);
            csvContent += "," + juce::String(trackCues.cues[i].isSet ? "1" : "0");
        }

        csvContent += "\n";
    }

    // Write to file
    if (hotCuesFile.replaceWithText(csvContent))
    {
        DBG("Hot cues saved successfully to: " + filePath);
        return true;
    }
    else
    {
        DBG("Failed to save hot cues to: " + filePath);
        return false;
    }
}

bool HotCueManager::loadHotCues()
{
    juce::String filePath = getHotCuesFilePath();
    juce::File hotCuesFile(filePath);

    if (!hotCuesFile.existsAsFile())
    {
        DBG("No existing hot cues file found");
        return false;
    }

    // Read the CSV file
    juce::String fileContent = hotCuesFile.loadFileAsString();
    juce::StringArray lines = juce::StringArray::fromLines(fileContent);

    hotCuesDatabase.clear();

    // Skip header line (index 0)
    for (int i = 1; i < lines.size(); ++i)
    {
        juce::StringArray tokens = juce::StringArray::fromTokens(lines[i], ",", "\"");

        if (tokens.size() >= 17) // trackPath + 8 cues * 2 fields each
        {
            juce::String trackPath = tokens[0];

            // Verify file still exists
            juce::File audioFile(trackPath);
            if (!audioFile.existsAsFile())
                continue;

            TrackHotCues trackCues(trackPath);

            // Load each cue
            for (int cueIndex = 0; cueIndex < 8; ++cueIndex)
            {
                int tokenIndex = 1 + (cueIndex * 2);

                double position = tokens[tokenIndex].getDoubleValue();
                bool isSet = tokens[tokenIndex + 1].getIntValue() == 1;

                if (isSet)
                {
                    trackCues.cues[cueIndex] = HotCue(position);
                }
            }

            hotCuesDatabase[trackPath] = trackCues;
        }
    }

    DBG("Hot cues loaded: " + juce::String(hotCuesDatabase.size()) + " tracks");
    return true;
}

juce::String HotCueManager::getHotCuesFilePath()
{
    // Save in user's documents folder
    juce::File documentsDir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
    juce::File hotCuesFile = documentsDir.getChildFile("OtodecksHotCues.csv");
    return hotCuesFile.getFullPathName();
}