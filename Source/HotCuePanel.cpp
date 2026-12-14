#include "HotCuePanel.h"
#include "DJAudioPlayer.h"

const juce::Colour HotCuePanel::cueColors[8] =
{
    juce::Colour(0xfff972b0),  // vivid pink
    juce::Colour(0xfffcb8d4),  // soft pink
    juce::Colour(0xfffadadd),  // blush
    juce::Colour(0xfff972b0),  // vivid pink
    juce::Colour(0xfffcb8d4),  // soft pink
    juce::Colour(0xfff0a0c8),  // mid pink
    juce::Colour(0xffe86aaa),  // deeper pink
    juce::Colour(0xfffadadd)   // blush
};

HotCuePanel::HotCuePanel(DJAudioPlayer* player, HotCueManager& cueManager)
    : djPlayer(player), hotCueManager(cueManager)
{
    for (int i = 0; i < 8; ++i)
    {
        addAndMakeVisible(hotCueButtons[i]);
        hotCueButtons[i].setButtonText(juce::String(i + 1));
        hotCueButtons[i].addListener(this);
        hotCueButtons[i].setComponentID("cue_" + juce::String(i));
        hotCueButtons[i].setColour(juce::TextButton::buttonColourId,
                                   cueColors[i].withAlpha(0.25f));
        hotCueButtons[i].setColour(juce::TextButton::textColourOffId,
                                   juce::Colours::lightgrey);

        addAndMakeVisible(hotCueLabels[i]);
        hotCueLabels[i].setText("--:--", juce::dontSendNotification);
        hotCueLabels[i].setJustificationType(juce::Justification::centred);
        hotCueLabels[i].setColour(juce::Label::textColourId, juce::Colours::darkgrey);
        hotCueLabels[i].setFont(juce::Font(10.0f));
    }

    addAndMakeVisible(clearAllButton);
    clearAllButton.addListener(this);
    clearAllButton.setColour(juce::TextButton::buttonColourId,  juce::Colour(0xff4a4449));
    clearAllButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
}

HotCuePanel::~HotCuePanel() {}

void HotCuePanel::paint(juce::Graphics& g)
{
    g.setColour(juce::Colour(0xff4a4449));
    g.fillRoundedRectangle(getLocalBounds().toFloat(), 6.0f);
    g.setColour(juce::Colour(0xfff972b0).withAlpha(0.3f));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1.0f), 6.0f, 1.0f);

    g.setColour(juce::Colours::white.withAlpha(0.6f));
    g.setFont(juce::Font(11.0f, juce::Font::bold));
    g.drawText("HOT CUES  (Shift+Click = Set  |  Right-Click = Clear)",
               getLocalBounds().removeFromTop(18),
               juce::Justification::centred);
}

void HotCuePanel::resized()
{
    auto area = getLocalBounds().reduced(6);
    area.removeFromTop(18); // title

    // Clear All at the bottom
    clearAllButton.setBounds(area.removeFromBottom(24).reduced(20, 2));
    area.removeFromBottom(4);

    // 8 buttons in 2 rows × 4 columns
    int cols      = 4;
    int rows      = 2;
    int btnH      = (area.getHeight() - rows * 16) / rows; // leave room for label
    int btnW      = area.getWidth() / cols;

    for (int i = 0; i < 8; ++i)
    {
        int col = i % cols;
        int row = i / cols;

        int x = area.getX() + col * btnW;
        int y = area.getY() + row * (btnH + 16);

        hotCueButtons[i].setBounds(x + 2, y,          btnW - 4, btnH);
        hotCueLabels [i].setBounds(x + 2, y + btnH,   btnW - 4, 14);
    }
}

void HotCuePanel::buttonClicked(juce::Button* button)
{
    if (button == &clearAllButton)
    {
        clearAllCues();
        return;
    }

    juce::String id = button->getComponentID();
    if (id.startsWith("cue_"))
    {
        int idx = id.substring(4).getIntValue();

        if (juce::ModifierKeys::getCurrentModifiers().isShiftDown())
            assignCue(idx);
        else
            triggerCue(idx);
    }
}

void HotCuePanel::refresh()
{
    updateButtonAppearance();
}

void HotCuePanel::loadCuesForTrack(const juce::String& trackPath)
{
    if (trackPath.isNotEmpty())
        currentCues = hotCueManager.getHotCues(trackPath);
    else
        currentCues = TrackHotCues();

    updateButtonAppearance();
}

void HotCuePanel::clearAllCues()
{
    currentCues.clearAll();
    saveCues();
    updateButtonAppearance();
}

void HotCuePanel::assignCue(int index)
{
    if (index < 0 || index >= 8) return;
    currentCues.cues[index] = HotCue(djPlayer->getPosition());
    saveCues();
    updateButtonAppearance();
}

void HotCuePanel::triggerCue(int index)
{
    if (index < 0 || index >= 8) return;

    if (currentCues.cues[index].isSet)
        djPlayer->setPosition(currentCues.cues[index].position);
    else
        assignCue(index);
}

void HotCuePanel::clearSingleCue(int index)
{
    if (index < 0 || index >= 8) return;
    currentCues.cues[index].clear();
    saveCues();
    updateButtonAppearance();
}

void HotCuePanel::saveCues()
{
    juce::String trackPath = djPlayer->getCurrentTrackPath();
    if (trackPath.isEmpty()) return;

    currentCues.trackPath = trackPath;
    hotCueManager.setHotCues(trackPath, currentCues);
}

void HotCuePanel::updateButtonAppearance()
{
    for (int i = 0; i < 8; ++i)
    {
        if (currentCues.cues[i].isSet)
        {
            hotCueButtons[i].setColour(juce::TextButton::buttonColourId,
                                       cueColors[i]);
            hotCueButtons[i].setColour(juce::TextButton::textColourOffId,
                                       juce::Colours::white);
            hotCueLabels[i].setText(currentCues.cues[i].getTimeString(),
                                    juce::dontSendNotification);
            hotCueLabels[i].setColour(juce::Label::textColourId,
                                      cueColors[i].brighter(0.3f));
        }
        else
        {
            hotCueButtons[i].setColour(juce::TextButton::buttonColourId,
                                       cueColors[i].withAlpha(0.25f));
            hotCueButtons[i].setColour(juce::TextButton::textColourOffId,
                                       juce::Colours::lightgrey);
            hotCueLabels[i].setText("--:--", juce::dontSendNotification);
            hotCueLabels[i].setColour(juce::Label::textColourId,
                                      juce::Colours::darkgrey);
        }
    }
}

void HotCuePanel::mouseDown(const juce::MouseEvent& e)
{
    if (!e.mods.isRightButtonDown())
        return;

    // Check if click landed on a cue button
    for (int i = 0; i < 8; ++i)
    {
        if (hotCueButtons[i].getBounds().contains(e.getPosition()))
        {
            clearSingleCue(i);
            return;
        }
    }
}