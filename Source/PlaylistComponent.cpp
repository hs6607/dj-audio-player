#include "PlaylistComponent.h"

PlaylistComponent::PlaylistComponent(DeckGUI*                  deck1,
                                     DeckGUI*                  deck2,
                                     juce::AudioFormatManager& fmtManager)
    : libraryManager(fmtManager),
      deckGUI1(deck1),
      deckGUI2(deck2),
      formatManager(fmtManager)
{
    // Table columns
    tableComponent.getHeader().addColumn("Track Name",     1, 250);
    tableComponent.getHeader().addColumn("Duration",       2, 80);
    tableComponent.getHeader().addColumn("BPM",            3, 80);
    tableComponent.getHeader().addColumn("Load to Deck 1", 4, 120);
    tableComponent.getHeader().addColumn("Load to Deck 2", 5, 120);
    tableComponent.getHeader().addColumn("Delete",         6, 80);
    tableComponent.setModel(this);
    addAndMakeVisible(tableComponent);

    // Add Tracks button
    addAndMakeVisible(addTracksButton);
    addTracksButton.addListener(this);
    addTracksButton.setColour(juce::TextButton::buttonColourId,  juce::Colour(0xfff972b0));
    addTracksButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xff282428));
    // Save Library button
    addAndMakeVisible(saveLibraryButton);
    saveLibraryButton.addListener(this);
    saveLibraryButton.setColour(juce::TextButton::buttonColourId,  juce::Colour(0xff4a4449));
    saveLibraryButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xfffcb8d4));

    // Search box
    addAndMakeVisible(searchBox);
    searchBox.setMultiLine(false);
    searchBox.onTextChange = [this]() { searchLibrary(searchBox.getText()); };
    searchBox.setTextToShowWhenEmpty("Search tracks...", juce::Colours::grey);
    searchBox.setColour(juce::TextEditor::backgroundColourId, juce::Colour(0xff4a4449));
    searchBox.setColour(juce::TextEditor::textColourId,       juce::Colour(0xfffadadd));
    searchBox.setColour(juce::TextEditor::outlineColourId,    juce::Colour(0xfff972b0));
    
    addAndMakeVisible(searchLabel);
    searchLabel.setText("Search:", juce::dontSendNotification);
    searchLabel.setColour(juce::Label::textColourId, juce::Colour(0xfffcb8d4));
    searchLabel.attachToComponent(&searchBox, true);

    // Build initial filtered view from loaded library
    rebuildFilteredTracks();
}

PlaylistComponent::~PlaylistComponent() {}

// ---------------------------------------------------------------------------
// Component

void PlaylistComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff282428));
    g.setColour(juce::Colour(0xfffcb8d4));
    g.setFont(14.0f);
    g.drawText("Music Library", getLocalBounds().removeFromTop(30),
               juce::Justification::centred, true);
}

void PlaylistComponent::resized()
{
    auto area = getLocalBounds();
    area.removeFromTop(30); // Title

    auto buttonRow = area.removeFromTop(40);
    addTracksButton  .setBounds(buttonRow.removeFromLeft(120).reduced(5));
    saveLibraryButton.setBounds(buttonRow.removeFromLeft(120).reduced(5));

    auto searchRow = area.removeFromTop(40);
    searchRow.removeFromLeft(60); // space for label
    searchBox.setBounds(searchRow.reduced(5));

    tableComponent.setBounds(area.reduced(5));
}

// ---------------------------------------------------------------------------
// TableListBoxModel

int PlaylistComponent::getNumRows()
{
    return static_cast<int>(filteredTracks.size());
}

void PlaylistComponent::paintRowBackground(juce::Graphics& g, int rowNumber,
                                           int /*width*/, int /*height*/,
                                           bool rowIsSelected)
{
    if (rowIsSelected)
        g.fillAll(juce::Colour(0xfff972b0).withAlpha(0.4f));
    else if (rowNumber % 2 == 0)
        g.fillAll(juce::Colour(0xff4a4449));
    else
        g.fillAll(juce::Colour(0xff3a3438));
}

void PlaylistComponent::paintCell(juce::Graphics& g, int rowNumber, int columnId,
                                  int width, int height, bool /*rowIsSelected*/)
{
    if (rowNumber >= static_cast<int>(filteredTracks.size()))
        return;

    g.setColour(juce::Colour(0xfffadadd));

    const Track& t = filteredTracks[rowNumber];

    if      (columnId == 1) g.drawText(t.fileName,           2, 0, width - 4, height, juce::Justification::centredLeft,  true);
    else if (columnId == 2) g.drawText(t.getDurationString(), 2, 0, width - 4, height, juce::Justification::centred,      true);
    else if (columnId == 3) g.drawText(t.getBPMString(),      2, 0, width - 4, height, juce::Justification::centred,      true);
}

juce::Component* PlaylistComponent::refreshComponentForCell(int rowNumber, int columnId,
                                                            bool /*isRowSelected*/,
                                                            juce::Component* existing)
{
    if (rowNumber >= static_cast<int>(filteredTracks.size()))
    {
        delete existing;
        return nullptr;
    }

    if (columnId == 4 || columnId == 5 || columnId == 6)
    {
        auto* btn = dynamic_cast<juce::TextButton*>(existing);
        if (btn == nullptr)
            btn = new juce::TextButton();

        if (columnId == 4)
        {
            btn->setButtonText("Deck 1");
            btn->setComponentID(juce::String(rowNumber) + "_deck1");
            btn->setColour(juce::TextButton::buttonColourId, juce::Colour(0xfff972b0));
        }
        else if (columnId == 5)
        {
            btn->setButtonText("Deck 2");
            btn->setComponentID(juce::String(rowNumber) + "_deck2");
            btn->setColour(juce::TextButton::buttonColourId, juce::Colour(0xfffcb8d4));
        }
        else // 6 = delete
        {
            btn->setButtonText("X");
            btn->setComponentID(juce::String(rowNumber) + "_delete");
            btn->setColour(juce::TextButton::buttonColourId, juce::Colour(0xff4a4449));
        }

        btn->setColour(juce::TextButton::textColourOffId, juce::Colour(0xff282428));
        btn->removeListener(this);
        btn->addListener(this);
        return btn;
    }

    delete existing;
    return nullptr;
}

// ---------------------------------------------------------------------------
// Button::Listener

void PlaylistComponent::buttonClicked(juce::Button* button)
{
    if (button == &addTracksButton)
    {
        loadTracksToLibrary();
        return;
    }

    if (button == &saveLibraryButton)
    {
        libraryManager.save();
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::InfoIcon,
            "Library Saved", "Music library has been saved successfully!");
        return;
    }

    // Row buttons: ID format is "<rowNumber>_<action>"
    juce::String id = button->getComponentID();
    int sep = id.indexOfChar('_');
    if (sep <= 0) return;

    int            row    = id.substring(0, sep).getIntValue();
    juce::String   action = id.substring(sep + 1);

    if      (action == "deck1")  loadTrackToDeck(row, 1);
    else if (action == "deck2")  loadTrackToDeck(row, 2);
    else if (action == "delete") deleteTrack(row);
}

// ---------------------------------------------------------------------------
// Private helpers

void PlaylistComponent::rebuildFilteredTracks(const juce::String& query)
{
    filteredTracks = libraryManager.search(query);
    tableComponent.updateContent();
}

void PlaylistComponent::loadTracksToLibrary()
{
    fileChooser = std::make_unique<juce::FileChooser>(
        "Select audio files to add to library...",
        juce::File{},
        "*.wav;*.mp3;*.aiff;*.flac;*.ogg"
    );

    auto flags = juce::FileBrowserComponent::openMode         |
                 juce::FileBrowserComponent::canSelectFiles   |
                 juce::FileBrowserComponent::canSelectMultipleItems;

    fileChooser->launchAsync(flags, [this](const juce::FileChooser& chooser)
    {
        juce::Array<juce::File> files = chooser.getResults();
        int added = libraryManager.addFiles(files);

        if (added > 0)
        {
            rebuildFilteredTracks(searchBox.getText());

    // Kick off BPM detection for newly added tracks that don't have BPM
    const auto& all = libraryManager.getAllTracks();
        for (const auto& track : all)
            {
               if (track.bpm == 0.0)
               detectBPMForTrack(track.filePath);  // <-- pass path instead
            }
        }
    });
}

void PlaylistComponent::loadTrackToDeck(int rowNumber, int deckNumber)
{
    if (rowNumber < 0 || rowNumber >= static_cast<int>(filteredTracks.size()))
        return;

    const Track& track = filteredTracks[rowNumber];
    DeckGUI* deck = (deckNumber == 1) ? deckGUI1 : deckGUI2;
    if (deck == nullptr) return;

    deck->loadFile(track.fileURL);

    if (track.bpm > 0)
    {
        deck->onBPMDetected(track.bpm, 0.0);
    }
    else
    {
        deck->onBPMDetected(-1, 0.0); // show "Detecting..."
        detectBPMForTrack(track.filePath);
    }
}

void PlaylistComponent::deleteTrack(int rowNumber)
{
    if (rowNumber < 0 || rowNumber >= static_cast<int>(filteredTracks.size()))
        return;

    juce::String pathToRemove = filteredTracks[rowNumber].filePath;
    libraryManager.removeTrack(pathToRemove);
    rebuildFilteredTracks(searchBox.getText());
}

void PlaylistComponent::searchLibrary(const juce::String& text)
{
    rebuildFilteredTracks(text);
}

void PlaylistComponent::detectBPMForTrack(const juce::String& filePath)
{
    juce::Thread::launch([this, filePath]()
    {
        juce::File audioFile(filePath);
        if (!audioFile.existsAsFile()) return;

        double bpm = bpmDetector.detectBPM(audioFile, formatManager);

        juce::MessageManager::callAsync([this, filePath, bpm]()
        {
            libraryManager.updateBPM(filePath, bpm);
            rebuildFilteredTracks(searchBox.getText());

            for (DeckGUI* deck : { deckGUI1, deckGUI2 })
            {
                if (deck != nullptr &&
                    deck->getDJPlayer()->getCurrentTrackPath() == filePath)
                {
                    deck->onBPMDetected(bpm, 0.0);
                }
            }
        });
    });
}
