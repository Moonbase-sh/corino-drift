#pragma once

#include <functional>

#include <juce_gui_basics/juce_gui_basics.h>

namespace drift::ui
{
    // A real, APVTS-attachable rotary control drawn in the DRIFT style (the arc
    // + tick come from DriftLookAndFeel::drawRotarySlider), with a value readout
    // and an uppercase label underneath. Attach the embedded slider() to a
    // parameter with a juce::SliderAttachment.
    class DriftKnob : public juce::Component
    {
    public:
        DriftKnob (juce::String label, juce::String unit);

        [[nodiscard]] juce::Slider& slider() noexcept { return slider_; }

        // How the numeric value is rendered (the unit is appended separately in a
        // smaller mono font). Defaults to a rounded integer.
        void setValueFormatter (std::function<juce::String (double)> fn);

        void paint (juce::Graphics& g) override;
        void resized() override;

    private:
        juce::Slider slider_ { juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::NoTextBox };
        juce::String label_;
        juce::String unit_;
        std::function<juce::String (double)> formatter_;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DriftKnob)
    };
}
