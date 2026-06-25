#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace drift
{
    // LookAndFeel that injects the bundled typefaces (Space Grotesk, JetBrains
    // Mono, Inter), the cool DRIFT palette, and the custom rotary drawing used
    // by DriftKnob. Toggle buttons (Freeze) are drawn as accent-lit pills.
    class DriftLookAndFeel : public juce::LookAndFeel_V4
    {
    public:
        DriftLookAndFeel();
        ~DriftLookAndFeel() override = default;

        juce::Typeface::Ptr getTypefaceForFont (const juce::Font& font) override;

        void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                               float sliderPosProportional, float rotaryStartAngle,
                               float rotaryEndAngle, juce::Slider&) override;

        void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour& backgroundColour,
                                   bool shouldDrawButtonAsHighlighted,
                                   bool shouldDrawButtonAsDown) override;

    private:
        juce::Typeface::Ptr spaceGrotesk_;
        juce::Typeface::Ptr inter_;
        juce::Typeface::Ptr mono_;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DriftLookAndFeel)
    };
}
