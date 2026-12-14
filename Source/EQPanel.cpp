#include "EQPanel.h"
#include "DJAudioPlayer.h"
#include "EQManager.h"

EQPanel::EQPanel(DJAudioPlayer* player, EQManager& eqMgr)
    : djPlayer(player), eqManager(eqMgr)
{
    // ---- Low knob ----
    addAndMakeVisible(lowEQSlider);
    lowEQSlider.setRange(-24.0, 24.0);
    lowEQSlider.setValue(0.0);
    lowEQSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    lowEQSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 52, 18);
    lowEQSlider.addListener(this);
    lowEQSlider.setTextValueSuffix(" dB");
    lowEQSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xfffadadd));
    lowEQSlider.setColour(juce::Slider::thumbColourId,            juce::Colour(0xfffadadd));

    addAndMakeVisible(lowEQLabel);
    lowEQLabel.setText("LOW", juce::dontSendNotification);
    lowEQLabel.setJustificationType(juce::Justification::centred);
    lowEQLabel.setColour(juce::Label::textColourId, juce::Colour(0xfffadadd));
    lowEQLabel.setFont(juce::Font(11.0f, juce::Font::bold));

    // ---- Mid knob ----
    addAndMakeVisible(midEQSlider);
    midEQSlider.setRange(-24.0, 24.0);
    midEQSlider.setValue(0.0);
    midEQSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    midEQSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 52, 18);
    midEQSlider.addListener(this);
    midEQSlider.setTextValueSuffix(" dB");
    midEQSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xfffcb8d4));
    midEQSlider.setColour(juce::Slider::thumbColourId,            juce::Colour(0xfffcb8d4));

    addAndMakeVisible(midEQLabel);
    midEQLabel.setText("MID", juce::dontSendNotification);
    midEQLabel.setJustificationType(juce::Justification::centred);
    midEQLabel.setColour(juce::Label::textColourId, juce::Colour(0xfffcb8d4));
    midEQLabel.setFont(juce::Font(11.0f, juce::Font::bold));

    // ---- High knob ----
    addAndMakeVisible(highEQSlider);
    highEQSlider.setRange(-24.0, 24.0);
    highEQSlider.setValue(0.0);
    highEQSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    highEQSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 52, 18);
    highEQSlider.addListener(this);
    highEQSlider.setTextValueSuffix(" dB");
    highEQSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xfff972b0));
    highEQSlider.setColour(juce::Slider::thumbColourId,            juce::Colour(0xfff972b0));

    addAndMakeVisible(highEQLabel);
    highEQLabel.setText("HIGH", juce::dontSendNotification);
    highEQLabel.setJustificationType(juce::Justification::centred);
    highEQLabel.setColour(juce::Label::textColourId, juce::Colour(0xfff972b0));
    highEQLabel.setFont(juce::Font(11.0f, juce::Font::bold));

    // ---- Reset button ----
    addAndMakeVisible(resetEQButton);
    resetEQButton.addListener(this);
    resetEQButton.setColour(juce::TextButton::buttonColourId,  juce::Colour(0xfff972b0));
    resetEQButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
}

EQPanel::~EQPanel() {}

void EQPanel::paint(juce::Graphics& g)
{
    g.setColour(juce::Colour(0xff4a4449));
    g.fillRoundedRectangle(getLocalBounds().toFloat(), 6.0f);
    g.setColour(juce::Colour(0xfff972b0).withAlpha(0.3f));

    g.setColour(juce::Colours::white.withAlpha(0.6f));
    g.setFont(juce::Font(11.0f, juce::Font::bold));
    g.drawText("EQUALISER", getLocalBounds().removeFromTop(18), juce::Justification::centred);
}

void EQPanel::resized()
{
    auto area = getLocalBounds().reduced(6);
    area.removeFromTop(18); // title

    // Reset button at the bottom
    resetEQButton.setBounds(area.removeFromBottom(26).reduced(20, 2));
    area.removeFromBottom(4);

    // Three knobs evenly across remaining space
    int knobW = area.getWidth() / 3;
    int labelH = 16;

    auto lowArea  = area.removeFromLeft(knobW).reduced(4, 0);
    auto midArea  = area.removeFromLeft(knobW).reduced(4, 0);
    auto highArea = area.reduced(4, 0);

    lowEQLabel .setBounds(lowArea .removeFromTop(labelH));
    midEQLabel .setBounds(midArea .removeFromTop(labelH));
    highEQLabel.setBounds(highArea.removeFromTop(labelH));

    lowEQSlider .setBounds(lowArea);
    midEQSlider .setBounds(midArea);
    highEQSlider.setBounds(highArea);
}

void EQPanel::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &lowEQSlider)
        djPlayer->setLowEQ(static_cast<float>(slider->getValue()));
    else if (slider == &midEQSlider)
        djPlayer->setMidEQ(static_cast<float>(slider->getValue()));
    else if (slider == &highEQSlider)
        djPlayer->setHighEQ(static_cast<float>(slider->getValue()));

    saveEQ(djPlayer->getCurrentTrackPath());
}

void EQPanel::buttonClicked(juce::Button* button)
{
    if (button == &resetEQButton)
        resetEQ();
}

void EQPanel::loadEQForTrack(const juce::String& trackPath)
{
    if (trackPath.isEmpty())
        return;

    TrackEQSettings settings = eqManager.getEQSettings(trackPath);

    // Apply to player
    djPlayer->setLowEQ (settings.currentEQ.lowGain);
    djPlayer->setMidEQ (settings.currentEQ.midGain);
    djPlayer->setHighEQ(settings.currentEQ.highGain);

    // Update sliders without triggering callbacks
    lowEQSlider .setValue(settings.currentEQ.lowGain,  juce::dontSendNotification);
    midEQSlider .setValue(settings.currentEQ.midGain,  juce::dontSendNotification);
    highEQSlider.setValue(settings.currentEQ.highGain, juce::dontSendNotification);
}

void EQPanel::resetEQ()
{
    lowEQSlider .setValue(0.0, juce::dontSendNotification);
    midEQSlider .setValue(0.0, juce::dontSendNotification);
    highEQSlider.setValue(0.0, juce::dontSendNotification);

    djPlayer->resetEQ();

    saveEQ(djPlayer->getCurrentTrackPath());
}

void EQPanel::saveEQ(const juce::String& trackPath)
{
    if (trackPath.isEmpty())
        return;

    TrackEQSettings settings(trackPath);
    settings.currentEQ.lowGain  = static_cast<float>(lowEQSlider .getValue());
    settings.currentEQ.midGain  = static_cast<float>(midEQSlider .getValue());
    settings.currentEQ.highGain = static_cast<float>(highEQSlider.getValue());

    eqManager.setEQSettings(trackPath, settings);
}
