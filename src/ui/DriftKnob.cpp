#include "DriftKnob.h"

#include "../Branding.h"

namespace drift::ui
{
    namespace { constexpr int kTextBand = 40; }

    DriftKnob::DriftKnob (juce::String label, juce::String unit)
        : label_ (std::move (label)), unit_ (std::move (unit))
    {
        formatter_ = [] (double v) { return juce::String (juce::roundToInt (v)); };

        slider_.setRotaryParameters (juce::degreesToRadians (225.0f),
                                     juce::degreesToRadians (225.0f + 270.0f),
                                     true);
        slider_.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        slider_.onValueChange = [this] { repaint(); };
        addAndMakeVisible (slider_);
    }

    void DriftKnob::setValueFormatter (std::function<juce::String (double)> fn)
    {
        formatter_ = std::move (fn);
        repaint();
    }

    void DriftKnob::resized()
    {
        auto b = getLocalBounds();
        slider_.setBounds (b.removeFromTop (juce::jmax (0, getHeight() - kTextBand)));
    }

    void DriftKnob::paint (juce::Graphics& g)
    {
        using namespace branding;

        const float bandY = (float) juce::jmax (0, getHeight() - kTextBand);

        // Value + unit on one line: value in display face, unit smaller + mono.
        juce::AttributedString text;
        text.setJustification (juce::Justification::centred);
        text.append (formatter_ ? formatter_ (slider_.getValue()) : juce::String (slider_.getValue(), 1),
                     branding::font (fonts::display, 20.0f, juce::Font::plain), colours::ice);
        if (unit_.isNotEmpty())
            text.append ("  " + unit_, branding::font (fonts::mono, 10.5f, juce::Font::plain), colours::iceMuted);
        text.draw (g, juce::Rectangle<float> (0.0f, bandY, (float) getWidth(), 22.0f));

        // Uppercase label.
        g.setFont (branding::font (fonts::mono, 10.0f, juce::Font::plain));
        g.setColour (colours::iceFaint);
        g.drawText (label_.toUpperCase(),
                    juce::Rectangle<int> (0, (int) bandY + 22, getWidth(), 16),
                    juce::Justification::centred);
    }
}
