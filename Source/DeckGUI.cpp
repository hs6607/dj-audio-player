#include "DeckGUI.h"

DeckGUI::DeckGUI(DJAudioPlayer*             player,
                 juce::AudioFormatManager&  fmtManager,
                 juce::AudioThumbnailCache& thumbCache,
                 HotCueManager&             cueManager,
                 EQManager&                 eqMgr)
    : djPlayer      (player),
      formatManager (fmtManager),
      transportPanel(player, fmtManager, thumbCache, this),
      eqPanel       (player, eqMgr),
      hotCuePanel   (player, cueManager)
{
    addAndMakeVisible(transportPanel);
    addAndMakeVisible(eqPanel);
    addAndMakeVisible(hotCuePanel);

    player->setVUMeter(&transportPanel.getVUMeter());

    startTimer(50);
}

DeckGUI::~DeckGUI()
{
    stopTimer();
    djPlayer->setVUMeter(nullptr);
}

void DeckGUI::paint(juce::Graphics& g)
{
    juce::ColourGradient grad(juce::Colour(0xff282428), 0, 0,
                              juce::Colour(0xff4a4449), 0, (float)getHeight(), false);
    g.setGradientFill(grad);
    g.fillAll();

    g.setColour(juce::Colour(0xfff972b0).withAlpha(0.15f));
    g.drawRect(getLocalBounds(), 1);
}

void DeckGUI::resized()
{
    auto area = getLocalBounds().reduced(4);

    int transportH = static_cast<int>(area.getHeight() * 0.58f);
    transportPanel.setBounds(area.removeFromTop(transportH));

    area.removeFromTop(4);

    int eqW = area.getWidth() / 3;
    eqPanel    .setBounds(area.removeFromLeft(eqW).reduced(0, 2));
    area.removeFromLeft(4);
    hotCuePanel.setBounds(area.reduced(0, 2));
}

void DeckGUI::timerCallback()
{
    transportPanel.timerTick();
    hotCuePanel.refresh();
}

void DeckGUI::transportLoadRequested()
{
    fileChooser = std::make_unique<juce::FileChooser>(
        "Select an audio file...",
        juce::File{},
        "*.wav;*.mp3;*.aiff;*.flac;*.ogg"
    );

    auto flags = juce::FileBrowserComponent::openMode |
                 juce::FileBrowserComponent::canSelectFiles;

    fileChooser->launchAsync(flags, [this](const juce::FileChooser& chooser)
    {
        juce::File chosen = chooser.getResult();
        if (chosen.existsAsFile())
            loadFile(juce::URL{ chosen });
    });
}

void DeckGUI::syncBPMRequested()
{
    if (otherDeck == nullptr || detectedBPM <= 0.0 || otherDeck->getDetectedBPM() <= 0.0)
    {
        juce::AlertWindow::showMessageBoxAsync(
            juce::AlertWindow::WarningIcon,
            "Cannot Sync BPM",
            "BPM must be detected on both decks before syncing.");
        return;
    }

    double newSpeed = otherDeck->getDetectedBPM() / detectedBPM;
    newSpeed = juce::jlimit(0.5, 2.0, newSpeed);

    djPlayer->setSpeed(newSpeed);
    transportPanel.setSpeedSlider(newSpeed);

    // Update current BPM display to reflect the shifted BPM,
    // keeping original BPM visible alongside it
    double shiftedBPM = originalBPM * newSpeed;
    detectedBPM = shiftedBPM;
    transportPanel.updateBPMDisplay(shiftedBPM, originalBPM);
}

void DeckGUI::resetSpeedRequested()
{
    djPlayer->setSpeed(1.0);
    transportPanel.setSpeedSlider(1.0);

    // Restore detected BPM to the original
    detectedBPM = originalBPM;

    // Pass same value for both — original BPM label will hide itself
    transportPanel.updateBPMDisplay(originalBPM, originalBPM);
}

void DeckGUI::loadFile(juce::URL audioURL)
{
    // Reset BPM state for the new track
    originalBPM = 0.0;
    detectedBPM = 0.0;

    djPlayer->loadURL(audioURL);

    juce::String path = djPlayer->getCurrentTrackPath();
    juce::String name = audioURL.getLocalFile().getFileNameWithoutExtension();

    transportPanel.setTrackName(name);
    transportPanel.loadFile(audioURL);
    eqPanel       .loadEQForTrack(path);
    hotCuePanel   .loadCuesForTrack(path);

    // Show "Detecting..." immediately then run detection
    transportPanel.updateBPMDisplay(-1.0, 0.0);
    detectBPMAsync(path);
}

void DeckGUI::onBPMDetected(double bpm, double origBPM)
{
    if (bpm > 0.0)
    {
        detectedBPM = bpm;

        // Store original only on first successful detection per track
        if (originalBPM <= 0.0)
            originalBPM = bpm;
    }

    transportPanel.updateBPMDisplay(bpm, originalBPM);
}

void DeckGUI::detectBPMAsync(const juce::String& filePath)
{
    juce::AudioFormatManager* fmtPtr = &formatManager;

    juce::Thread::launch([this, filePath, fmtPtr]()
    {
        juce::File audioFile(filePath);

        if (!audioFile.existsAsFile())
        {
            juce::MessageManager::callAsync([this]()
            {
                onBPMDetected(0.0, 0.0);
            });
            return;
        }

        double bpm = bpmDetector.detectBPM(audioFile, *fmtPtr);

        juce::MessageManager::callAsync([this, bpm, filePath]()
        {
            // Only apply if this track is still loaded
            if (djPlayer->getCurrentTrackPath() == filePath)
                onBPMDetected(bpm, 0.0);
        });
    });
}

void DeckGUI::resetVolumeRequested()
{
    if (onResetVolume != nullptr)
        onResetVolume();
}
