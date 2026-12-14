#include "EQManager.h"

EQManager::EQManager()
{
    // Load existing EQ settings on startup
    loadEQSettings();
}

EQManager::~EQManager()
{
    // Auto-save EQ settings on exit
    saveEQSettings();
}

TrackEQSettings EQManager::getEQSettings(const juce::String& trackPath)
{
    auto it = eqDatabase.find(trackPath);
    if (it != eqDatabase.end())
    {
        return it->second;
    }

    // Return neutral EQ settings if track not found
    return TrackEQSettings(trackPath);
}

void EQManager::setEQSettings(const juce::String& trackPath, const TrackEQSettings& eqSettings)
{
    eqDatabase[trackPath] = eqSettings;

    // Auto-save after setting
    saveEQSettings();
}

void EQManager::resetTrackEQ(const juce::String& trackPath)
{
    auto it = eqDatabase.find(trackPath);
    if (it != eqDatabase.end())
    {
        it->second.resetToOriginal();
        saveEQSettings();
    }
}

bool EQManager::saveEQSettings()
{
    juce::String filePath = getEQFilePath();
    juce::File eqFile(filePath);

    // Create CSV format: trackPath,orig_low,orig_mid,orig_high,curr_low,curr_mid,curr_high
    juce::String csvContent = "trackPath,orig_low,orig_mid,orig_high,curr_low,curr_mid,curr_high\n";

    // Write data for each track
    for (const auto& pair : eqDatabase)
    {
        const TrackEQSettings& trackEQ = pair.second;

        csvContent += trackEQ.trackPath + ",";

        // Original EQ settings
        csvContent += juce::String(trackEQ.originalEQ.lowGain) + ",";
        csvContent += juce::String(trackEQ.originalEQ.midGain) + ",";
        csvContent += juce::String(trackEQ.originalEQ.highGain) + ",";

        // Current EQ settings
        csvContent += juce::String(trackEQ.currentEQ.lowGain) + ",";
        csvContent += juce::String(trackEQ.currentEQ.midGain) + ",";
        csvContent += juce::String(trackEQ.currentEQ.highGain) + "\n";
    }

    // Write to file
    if (eqFile.replaceWithText(csvContent))
    {
        DBG("EQ settings saved successfully to: " + filePath);
        return true;
    }
    else
    {
        DBG("Failed to save EQ settings to: " + filePath);
        return false;
    }
}

bool EQManager::loadEQSettings()
{
    juce::String filePath = getEQFilePath();
    juce::File eqFile(filePath);

    if (!eqFile.existsAsFile())
    {
        DBG("No existing EQ settings file found");
        return false;
    }

    // Read the CSV file
    juce::String fileContent = eqFile.loadFileAsString();
    juce::StringArray lines = juce::StringArray::fromLines(fileContent);

    eqDatabase.clear();

    // Skip header line (index 0)
    for (int i = 1; i < lines.size(); ++i)
    {
        juce::StringArray tokens = juce::StringArray::fromTokens(lines[i], ",", "\"");

        if (tokens.size() >= 7)
        {
            juce::String trackPath = tokens[0];

            // Verify file still exists
            juce::File audioFile(trackPath);
            if (!audioFile.existsAsFile())
                continue;

            TrackEQSettings trackEQ(trackPath);

            // Load original EQ settings
            trackEQ.originalEQ.lowGain = tokens[1].getFloatValue();
            trackEQ.originalEQ.midGain = tokens[2].getFloatValue();
            trackEQ.originalEQ.highGain = tokens[3].getFloatValue();

            // Load current EQ settings
            trackEQ.currentEQ.lowGain = tokens[4].getFloatValue();
            trackEQ.currentEQ.midGain = tokens[5].getFloatValue();
            trackEQ.currentEQ.highGain = tokens[6].getFloatValue();

            eqDatabase[trackPath] = trackEQ;
        }
    }

    DBG("EQ settings loaded: " + juce::String(eqDatabase.size()) + " tracks");
    return true;
}

juce::String EQManager::getEQFilePath()
{
    // Save in user's documents folder
    juce::File documentsDir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
    juce::File eqFile = documentsDir.getChildFile("OtodecksEQSettings.csv");
    return eqFile.getFullPathName();
}