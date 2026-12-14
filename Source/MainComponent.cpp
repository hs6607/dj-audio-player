#include "MainComponent.h"

MainComponent::MainComponent()
{
    formatManager.registerBasicFormats();

    mixerSource.addInputSource(&player1, false);
    mixerSource.addInputSource(&player2, false);

    addAndMakeVisible(deckGUI1);
    addAndMakeVisible(deckGUI2);
    addAndMakeVisible(playlistComponent);

    // ---- Crossfader ----
    addAndMakeVisible(crossfader);
    crossfader.setRange(0.0, 1.0);
    crossfader.setValue(0.5);
    crossfader.setSliderStyle(juce::Slider::LinearHorizontal);
    crossfader.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    crossfader.addListener(this);
    crossfader.setColour(juce::Slider::thumbColourId,  juce::Colour(0xfffcb8d4));
    crossfader.setColour(juce::Slider::trackColourId,  juce::Colour(0xfff972b0).withAlpha(0.4f));
    crossfader.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff282428));

    addAndMakeVisible(crossfaderLabel);
    crossfaderLabel.setText("CROSSFADER", juce::dontSendNotification);
    crossfaderLabel.setJustificationType(juce::Justification::centred);
    crossfaderLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    crossfaderLabel.setFont(juce::Font(11.0f, juce::Font::bold));

    addAndMakeVisible(deck1Label);
    deck1Label.setText("DECK 1", juce::dontSendNotification);
    deck1Label.setJustificationType(juce::Justification::centredLeft);
    deck1Label.setColour(juce::Label::textColourId, juce::Colour(0xfff972b0));
    deck1Label.setFont(juce::Font(11.0f, juce::Font::bold));

    addAndMakeVisible(deck2Label);
    deck2Label.setText("DECK 2", juce::dontSendNotification);
    deck2Label.setJustificationType(juce::Justification::centredRight);
    deck2Label.setColour(juce::Label::textColourId, juce::Colour(0xfff972b0));
    deck2Label.setFont(juce::Font(11.0f, juce::Font::bold));
    
    deckGUI1.setOtherDeck(&deckGUI2);
    deckGUI2.setOtherDeck(&deckGUI1);
    
    deckGUI1.onResetVolume = [this]() { centreAndApplyCrossfader(); };
    deckGUI2.onResetVolume = [this]() { centreAndApplyCrossfader(); };

    updateCrossfaderGains(0.5);

    setSize(900, 900);
    setAudioChannels(0, 2);
}

MainComponent::~MainComponent()
{
    shutdownAudio();
}

void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    player1.prepareToPlay(samplesPerBlockExpected, sampleRate);
    player2.prepareToPlay(samplesPerBlockExpected, sampleRate);
    mixerSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    mixerSource.getNextAudioBlock(bufferToFill);
}

void MainComponent::releaseResources()
{
    player1.releaseResources();
    player2.releaseResources();
    mixerSource.releaseResources();
}

void MainComponent::paint(juce::Graphics& g)
{
    juce::ColourGradient bg(juce::Colour(0xff282428), 0, 0,
                            juce::Colour(0xff1e1c1e), 0, (float)getHeight(), false);
    g.setGradientFill(bg);
    g.fillAll();
}

void MainComponent::resized()
{
    auto area = getLocalBounds();

    // Decks: top 58 %
    int deckH = static_cast<int>(getHeight() * 0.58f);
    auto decksArea = area.removeFromTop(deckH);
    deckGUI1.setBounds(decksArea.removeFromLeft(getWidth() / 2));
    deckGUI2.setBounds(decksArea);

    // Crossfader strip: 52 px
    auto xfadeArea = area.removeFromTop(52);
    int  sideW     = 60;
    deck1Label      .setBounds(xfadeArea.removeFromLeft (sideW).reduced(4, 0));
    deck2Label      .setBounds(xfadeArea.removeFromRight(sideW).reduced(4, 0));
    crossfaderLabel .setBounds(xfadeArea.removeFromTop(18));
    crossfader      .setBounds(xfadeArea.reduced(8, 4));

    // Playlist: remainder
    playlistComponent.setBounds(area);
}

void MainComponent::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &crossfader)
        updateCrossfaderGains(slider->getValue());
}

void MainComponent::updateCrossfaderGains(double value)
{
    double angle = value * juce::MathConstants<double>::halfPi;
    float g1 = (float)std::cos(angle);
    float g2 = (float)std::sin(angle);

    player1.setGain(g1);
    player2.setGain(g2);

    deckGUI1.setVolSlider(g1);
    deckGUI2.setVolSlider(g2);
}

void MainComponent::centreAndApplyCrossfader()
{
    crossfader.setValue(0.5, juce::sendNotification);
}