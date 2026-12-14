#include "WaveformDisplay.h"

WaveformDisplay::WaveformDisplay(juce::AudioFormatManager& formatManager,
                                 juce::AudioThumbnailCache& thumbCache,
                                 DJAudioPlayer*             player)
    : thumbnail(512, formatManager, thumbCache),
      djPlayer(player)
{
    thumbnail.addChangeListener(this);
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
}

WaveformDisplay::~WaveformDisplay()
{
    thumbnail.removeChangeListener(this);
}

void WaveformDisplay::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    // Background
    g.setColour(juce::Colour(0xff0a0a1a));
    g.fillRoundedRectangle(bounds, 4.0f);

    // Border
    g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.25f));
    g.drawRoundedRectangle(bounds.reduced(0.5f), 4.0f, 1.0f);

    if (!fileLoaded)
    {
        g.setColour(juce::Colours::white.withAlpha(0.2f));
        g.setFont(juce::Font(13.0f, juce::Font::italic));
        g.drawText("No track loaded", bounds, juce::Justification::centred);
        return;
    }

    // Waveform — split at playhead into played (dim) and unplayed (bright)
    double posRelative = djPlayer->getPositionRelative();
    if (!std::isfinite(posRelative)) posRelative = 0.0;

    float splitX = (float)(posRelative * getWidth());

    // Played portion (behind playhead) — muted teal
    g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.35f));
    thumbnail.drawChannel(g,
        juce::Rectangle<int>(0, 0, (int)splitX, getHeight()),
        0.0,
        thumbnail.getTotalLength() * posRelative,
        0, 1.0f);

    // Unplayed portion — bright cyan
    g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.85f));
    thumbnail.drawChannel(g,
        juce::Rectangle<int>((int)splitX, 0, getWidth() - (int)splitX, getHeight()),
        thumbnail.getTotalLength() * posRelative,
        thumbnail.getTotalLength(),
        0, 1.0f);

    // Centre zero line
    g.setColour(juce::Colours::white.withAlpha(0.08f));
    g.drawHorizontalLine(getHeight() / 2, 2.0f, (float)getWidth() - 2.0f);

    // Playhead — bright vertical line with glow effect
    g.setColour(juce::Colour(0xffffffff).withAlpha(0.9f));
    g.drawVerticalLine((int)splitX, 2.0f, (float)getHeight() - 2.0f);

    // Glow around playhead
    g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.3f));
    g.drawVerticalLine(juce::jmax(0, (int)splitX - 1), 2.0f, (float)getHeight() - 2.0f);
    g.drawVerticalLine(juce::jmin(getWidth() - 1, (int)splitX + 1), 2.0f, (float)getHeight() - 2.0f);
}

void WaveformDisplay::resized() {}

void WaveformDisplay::mouseDown(const juce::MouseEvent& e)
{
    djPlayer->setPositionRelative(xToPosition((float)e.x));
}

void WaveformDisplay::mouseDrag(const juce::MouseEvent& e)
{
    djPlayer->setPositionRelative(xToPosition((float)e.x));
}

void WaveformDisplay::changeListenerCallback(juce::ChangeBroadcaster* /*source*/)
{
    fileLoaded = true;
    repaint();
}

void WaveformDisplay::setFile(const juce::URL& audioURL)
{
    fileLoaded = false;
    thumbnail.setSource(new juce::FileInputSource(audioURL.getLocalFile()));
    repaint();
}

void WaveformDisplay::timerTick()
{
    if (fileLoaded)
        repaint();
}

double WaveformDisplay::xToPosition(float x) const
{
    return juce::jlimit(0.0, 1.0, (double)x / (double)getWidth());
}
