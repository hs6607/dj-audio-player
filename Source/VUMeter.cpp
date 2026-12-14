#include "VUMeter.h"

VUMeter::VUMeter()
{
    startTimerHz(20); // 20 fps is plenty for a level meter
}

VUMeter::~VUMeter()
{
    stopTimer();
}

void VUMeter::timerCallback()
{
    float newLevel = currentLevel.exchange(0.0f);

    // Smooth decay
    displayLevel = juce::jmax(newLevel, displayLevel * kDecayRate);

    // Peak hold
    if (displayLevel >= peakLevel)
    {
        peakLevel     = displayLevel;
        peakHoldTimer = kPeakHoldFrames;
    }
    else if (peakHoldTimer > 0)
    {
        --peakHoldTimer;
    }
    else
    {
        peakLevel *= kDecayRate;
    }

    repaint();
}

void VUMeter::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    float h = bounds.getHeight();

    // Background
    g.setColour(juce::Colour(0xff0a0a1a));
    g.fillRoundedRectangle(bounds, 3.0f);

    // Segmented meter — green / yellow / red zones
    int    numSegments = 24;
    float  segH        = (h - numSegments) / numSegments;
    float  levelNorm   = juce::jlimit(0.0f, 1.0f, displayLevel);

    for (int i = 0; i < numSegments; ++i)
    {
        float segNorm = 1.0f - (float)i / numSegments; // top = loud

        float y = bounds.getY() + i * (segH + 1.0f);
        juce::Rectangle<float> seg(bounds.getX() + 2,
                                   y,
                                   bounds.getWidth() - 4,
                                   segH);

        bool lit = (levelNorm >= segNorm - (1.0f / numSegments));

        juce::Colour segColour;
        if (segNorm > 0.85f)       // top 15% = red / clip
            segColour = lit ? juce::Colour(0xffff3b6d) : juce::Colour(0xff3a0a14);
        else if (segNorm > 0.65f)  // next 20% = yellow / hot
            segColour = lit ? juce::Colour(0xfffeca57) : juce::Colour(0xff3a2e0a);
        else                        // rest = green / normal
            segColour = lit ? juce::Colour(0xff1dd1a1) : juce::Colour(0xff0a2e25);

        g.setColour(segColour);
        g.fillRoundedRectangle(seg, 1.5f);
    }

    // Peak hold tick
    float peakY = bounds.getY() + (1.0f - juce::jlimit(0.0f, 1.0f, peakLevel)) * h;
    g.setColour(juce::Colours::white.withAlpha(0.85f));
    g.fillRect(bounds.getX() + 2.0f, peakY - 1.0f, bounds.getWidth() - 4.0f, 2.0f);

    // Border
    g.setColour(juce::Colour(0xff00d9ff).withAlpha(0.2f));
    g.drawRoundedRectangle(bounds, 3.0f, 1.0f);
}

void VUMeter::resized() {}

void VUMeter::pushSamples(const float* samples, int numSamples)
{
    float peak = 0.0f;
    for (int i = 0; i < numSamples; ++i)
        peak = juce::jmax(peak, std::abs(samples[i]));

    // Keep the highest peak since last timer tick
    float prev = currentLevel.load();
    while (peak > prev && !currentLevel.compare_exchange_weak(prev, peak))
    {}
}

void VUMeter::resetPeak()
{
    peakLevel     = 0.0f;
    peakHoldTimer = 0;
}
