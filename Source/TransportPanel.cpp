#include "TransportPanel.h"
#include "DJAudioPlayer.h"

TransportPanel::TransportPanel(DJAudioPlayer*             player,
                               juce::AudioFormatManager&  formatManager,
                               juce::AudioThumbnailCache& thumbCache,
                               Listener*                  listener)
    : djPlayer          (player),
      transportListener (listener),
      waveformDisplay   (formatManager, thumbCache, player)
{
    const juce::Colour accentCyan   = juce::Colour(0xfff972b0);  // vivid pink — primary accent
    const juce::Colour accentRed    = juce::Colour(0xfff972b0);  // vivid pink — stop button
    const juce::Colour accentBlue   = juce::Colour(0xfffcb8d4);  // soft pink — load button
    const juce::Colour accentOrange = juce::Colour(0xfffadadd);  // blush — volume slider
    const juce::Colour accentPurple = juce::Colour(0xfffcb8d4);  // soft pink — speed slider
    const juce::Colour dimBg        = juce::Colour(0xff4a4449);  // charcoal — reset buttons
    
    // Track name
    addAndMakeVisible(trackNameLabel);
    trackNameLabel.setText("No Track Loaded", juce::dontSendNotification);
    trackNameLabel.setJustificationType(juce::Justification::centred);
    trackNameLabel.setColour(juce::Label::textColourId, accentCyan.withAlpha(0.85f));
    trackNameLabel.setFont(juce::Font(13.0f, juce::Font::bold));

    // Waveform + VU meter
    addAndMakeVisible(waveformDisplay);
    addAndMakeVisible(vuMeter);

    // Play
    addAndMakeVisible(playButton);
    playButton.addListener(this);
    playButton.setColour(juce::TextButton::buttonColourId,  accentCyan);
    playButton.setColour(juce::TextButton::textColourOffId, juce::Colours::black);

    // Stop
    addAndMakeVisible(stopButton);
    stopButton.addListener(this);
    stopButton.setColour(juce::TextButton::buttonColourId,  accentRed);
    stopButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);

    // Load
    addAndMakeVisible(loadButton);
    loadButton.addListener(this);
    loadButton.setColour(juce::TextButton::buttonColourId,  accentBlue);
    loadButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);

    // Sync BPM
    addAndMakeVisible(syncButton);
    syncButton.addListener(this);
    syncButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xfff972b0));
    syncButton.setColour(juce::TextButton::textColourOffId, juce::Colours::black);
    syncButton.setTooltip("Match this deck's speed to the other deck's BPM");

    // Reset volume button
    addAndMakeVisible(resetVolButton);
    resetVolButton.addListener(this);
    resetVolButton.setColour(juce::TextButton::buttonColourId,  dimBg);
    resetVolButton.setColour(juce::TextButton::textColourOffId, juce::Colours::lightgrey);
    resetVolButton.setTooltip("Reset volume to 50%");

    // Reset speed button
    addAndMakeVisible(resetSpdButton);
    resetSpdButton.addListener(this);
    resetSpdButton.setColour(juce::TextButton::buttonColourId,  dimBg);
    resetSpdButton.setColour(juce::TextButton::textColourOffId, juce::Colours::lightgrey);
    resetSpdButton.setTooltip("Reset speed to 1.0x and restore original BPM");

    // Position slider
    addAndMakeVisible(posSlider);
    posSlider.setRange(0.0, 1.0);
    posSlider.setValue(0.0);
    posSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    posSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    posSlider.addListener(this);
    posSlider.setColour(juce::Slider::thumbColourId, accentCyan);
    posSlider.setColour(juce::Slider::trackColourId, accentCyan.withAlpha(0.3f));

    // Time readout
    addAndMakeVisible(timeLabel);
    timeLabel.setText("0:00 / 0:00", juce::dontSendNotification);
    timeLabel.setJustificationType(juce::Justification::centred);
    timeLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    timeLabel.setFont(juce::Font(juce::Font::getDefaultMonospacedFontName(), 12.0f, juce::Font::plain));

    // BPM label
    addAndMakeVisible(bpmLabel);
    bpmLabel.setText("BPM:", juce::dontSendNotification);
    bpmLabel.setJustificationType(juce::Justification::centredRight);
    bpmLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    bpmLabel.setFont(juce::Font(13.0f, juce::Font::bold));

    // BPM value
    addAndMakeVisible(bpmValueLabel);
    bpmValueLabel.setText("---", juce::dontSendNotification);
    bpmValueLabel.setJustificationType(juce::Justification::centredLeft);
    bpmValueLabel.setColour(juce::Label::textColourId, juce::Colours::grey);
    bpmValueLabel.setFont(juce::Font(14.0f, juce::Font::bold));

    // Original BPM label (shown in grey italics when speed has been changed)
    addAndMakeVisible(originalBPMLabel);
    originalBPMLabel.setText("", juce::dontSendNotification);
    originalBPMLabel.setJustificationType(juce::Justification::centredLeft);
    originalBPMLabel.setColour(juce::Label::textColourId, juce::Colours::grey);
    originalBPMLabel.setFont(juce::Font(11.0f, juce::Font::italic));

    // Volume slider
    addAndMakeVisible(volSlider);
    volSlider.setRange(0.0, 1.0);
    volSlider.setValue(0.707);
    volSlider.setSliderStyle(juce::Slider::LinearVertical);
    volSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    volSlider.addListener(this);
    volSlider.setColour(juce::Slider::thumbColourId, accentOrange);
    volSlider.setColour(juce::Slider::trackColourId, accentOrange.withAlpha(0.3f));

    addAndMakeVisible(volLabel);
    volLabel.setText("VOL", juce::dontSendNotification);
    volLabel.setJustificationType(juce::Justification::centred);
    volLabel.setColour(juce::Label::textColourId, accentOrange);
    volLabel.setFont(juce::Font(10.0f, juce::Font::bold));

    // Speed slider
    addAndMakeVisible(speedSlider);
    speedSlider.setRange(0.5, 2.0);
    speedSlider.setValue(1.0);
    speedSlider.setSliderStyle(juce::Slider::LinearVertical);
    speedSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    speedSlider.addListener(this);
    speedSlider.setColour(juce::Slider::thumbColourId, accentPurple);
    speedSlider.setColour(juce::Slider::trackColourId, accentPurple.withAlpha(0.3f));

    addAndMakeVisible(speedLabel);
    speedLabel.setText("SPD", juce::dontSendNotification);
    speedLabel.setJustificationType(juce::Justification::centred);
    speedLabel.setColour(juce::Label::textColourId, accentPurple);
    speedLabel.setFont(juce::Font(10.0f, juce::Font::bold));
}

TransportPanel::~TransportPanel() {}

void TransportPanel::paint(juce::Graphics& g)
{
    g.setColour(juce::Colour(0xff4a4449));
    g.fillRoundedRectangle(getLocalBounds().toFloat(), 6.0f);
    g.setColour(juce::Colour(0xfff972b0).withAlpha(0.3f));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(0.5f), 6.0f, 1.0f);
}

void TransportPanel::resized()
{
    auto area = getLocalBounds().reduced(6);

    // Track name
    trackNameLabel.setBounds(area.removeFromTop(22));
    area.removeFromTop(3);

    // Waveform + VU meter
    auto waveRow = area.removeFromTop(70);
    vuMeter        .setBounds(waveRow.removeFromRight(18).reduced(1, 0));
    waveformDisplay.setBounds(waveRow.reduced(0, 2));
    area.removeFromTop(3);

    // Position slider + time label
    auto posRow = area.removeFromTop(22);
    timeLabel.setBounds(posRow.removeFromRight(100));
    posSlider.setBounds(posRow);
    area.removeFromTop(4);

    // Button row: PLAY | STOP | LOAD | SYNC
    auto btnRow = area.removeFromTop(30);
    int  btnW   = btnRow.getWidth() / 4;
    playButton.setBounds(btnRow.removeFromLeft(btnW).reduced(2, 1));
    stopButton.setBounds(btnRow.removeFromLeft(btnW).reduced(2, 1));
    loadButton.setBounds(btnRow.removeFromLeft(btnW).reduced(2, 1));
    syncButton.setBounds(btnRow.reduced(2, 1));
    area.removeFromTop(4);

    // BPM row: label | current BPM | original BPM
    auto bpmRow = area.removeFromTop(22);
    bpmLabel        .setBounds(bpmRow.removeFromLeft(42));
    bpmValueLabel   .setBounds(bpmRow.removeFromLeft(100));
    originalBPMLabel.setBounds(bpmRow);
    area.removeFromTop(4);

    // Vol + Speed sliders with reset buttons
    int  sliderW   = area.getWidth() / 2;
    auto volArea   = area.removeFromLeft(sliderW).reduced(8, 0);
    auto speedArea = area.reduced(8, 0);

    volLabel      .setBounds(volArea  .removeFromTop(14));
    resetVolButton.setBounds(volArea  .removeFromTop(20).reduced(6, 1));
    volSlider     .setBounds(volArea);

    speedLabel    .setBounds(speedArea.removeFromTop(14));
    resetSpdButton.setBounds(speedArea.removeFromTop(20).reduced(6, 1));
    speedSlider   .setBounds(speedArea);
}

void TransportPanel::buttonClicked(juce::Button* button)
{
    if (button == &playButton)
    {
        djPlayer->start();
    }
    else if (button == &stopButton)
    {
        djPlayer->stop();
    }
    else if (button == &loadButton)
    {
        if (transportListener != nullptr)
            transportListener->transportLoadRequested();
    }
    else if (button == &syncButton)
    {
        if (transportListener != nullptr)
            transportListener->syncBPMRequested();
    }
    else if (button == &resetVolButton)
    {
        volSlider.setValue(0.5, juce::sendNotification);
    }
    else if (button == &resetSpdButton)
    {
        speedSlider.setValue(1.0, juce::sendNotification);
        if (transportListener != nullptr)
            transportListener->resetSpeedRequested();
    }
    else if (button == &resetVolButton)
    {
    volSlider.setValue(0.5, juce::sendNotification);
    if (transportListener != nullptr)
        transportListener->resetVolumeRequested();
    }
}

void TransportPanel::sliderValueChanged(juce::Slider* slider)
{
    if      (slider == &volSlider)   djPlayer->setGain(slider->getValue());
    else if (slider == &speedSlider) djPlayer->setSpeed(slider->getValue());
    else if (slider == &posSlider)   djPlayer->setPositionRelative(slider->getValue());
}

void TransportPanel::timerTick()
{
    double pos = djPlayer->getPositionRelative();
    if (std::isfinite(pos))
        posSlider.setValue(pos, juce::dontSendNotification);

    updateTimeLabel();
    waveformDisplay.timerTick();
}

void TransportPanel::updateTimeLabel()
{
    double pos = djPlayer->getPosition();
    double len = djPlayer->getLengthInSeconds();

    auto fmt = [](double secs) -> juce::String
    {
        if (secs < 0.0) secs = 0.0;
        int m = (int)secs / 60;
        int s = (int)secs % 60;
        return juce::String(m) + ":" + juce::String(s).paddedLeft('0', 2);
    };

    timeLabel.setText(len > 0.0 ? fmt(pos) + " / " + fmt(len)
                                : "0:00 / 0:00",
                      juce::dontSendNotification);
}

void TransportPanel::updateBPMDisplay(double currentBPM, double origBPM)
{
    if (currentBPM > 0.0)
    {
        bpmValueLabel.setText(juce::String(currentBPM, 1) + " BPM",
                              juce::dontSendNotification);
        bpmValueLabel.setColour(juce::Label::textColourId, juce::Colour(0xfff972b0));
    }
    else if (currentBPM < 0.0) // -1 = detecting
    {
        bpmValueLabel.setText("Detecting...", juce::dontSendNotification);
        bpmValueLabel.setColour(juce::Label::textColourId, juce::Colour(0xffff6b35));
    }
    else // 0 = nothing detected
    {
        bpmValueLabel.setText("N/A", juce::dontSendNotification);
        bpmValueLabel.setColour(juce::Label::textColourId, juce::Colours::grey);
    }

    // Show original BPM alongside only when speed has been shifted
    if (origBPM > 0.0 && currentBPM > 0.0 &&
        std::abs(currentBPM - origBPM) > 0.05)
    {
        originalBPMLabel.setText("(orig: " + juce::String(origBPM, 1) + ")",
                                 juce::dontSendNotification);
    }
    else
    {
        originalBPMLabel.setText("", juce::dontSendNotification);
    }
}

void TransportPanel::setSpeedSlider(double value)
{
    speedSlider.setValue(value, juce::dontSendNotification);
}

void TransportPanel::setTrackName(const juce::String& name)
{
    trackNameLabel.setText(name.isEmpty() ? "No Track Loaded" : name,
                           juce::dontSendNotification);
}

void TransportPanel::loadFile(const juce::URL& audioURL)
{
    waveformDisplay.setFile(audioURL);
}

void TransportPanel::setVolSlider(double value)
{
    volSlider.setValue(value, juce::dontSendNotification);
}