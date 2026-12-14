#pragma once
#include <JuceHeader.h>

class CustomTheme : public juce::LookAndFeel_V4 {
public:
    CustomTheme() {
        setColour(juce::Slider::thumbColourId, juce::Colour(0xfff972b0));
        setColour(juce::TextButton::buttonColourId, juce::Colour(0xfff0a0c8));
        setColour(juce::Label::textColourId, juce::Colours::antiquewhite);
    }
};