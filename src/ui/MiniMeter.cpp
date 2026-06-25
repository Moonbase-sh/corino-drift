#include "MiniMeter.h"

#include "../Branding.h"

#include <cmath>

namespace drift::ui
{
    MiniMeter::MiniMeter (juce::String label, float startLevel01, float startDb)
        : label_ (std::move (label)),
          level_ (startLevel01),
          targetLevel_ (startLevel01),
          db_ (startDb)
    {
        setInterceptsMouseClicks (false, false);
        startTimerHz (10);
    }

    MiniMeter::~MiniMeter() { stopTimer(); }

    void MiniMeter::timerCallback()
    {
        if (rng_.nextFloat() > 0.85f)
            targetLevel_ = juce::jlimit (0.25f, 0.95f, targetLevel_ + (rng_.nextFloat() - 0.5f) * 0.15f);

        level_ += (targetLevel_ - level_) * 0.15f;
        const float targetDb = 20.0f * std::log10 (juce::jmax (level_, 1.0e-4f));
        db_ += (targetDb - db_) * 0.05f;
        repaint();
    }

    void MiniMeter::paint (juce::Graphics& g)
    {
        using namespace branding;
        auto bounds = getLocalBounds();

        g.setFont (branding::font (fonts::mono, 10.0f, juce::Font::plain));
        g.setColour (colours::iceMuted);
        g.drawText (label_, bounds.removeFromLeft (28), juce::Justification::centredLeft, false);

        auto strip = bounds.removeFromLeft (56).reduced (0, 8).toFloat();
        g.setColour (colours::surfaceFill);
        g.fillRoundedRectangle (strip, 2.0f);

        auto fill = strip.withWidth (strip.getWidth() * juce::jlimit (0.0f, 1.0f, level_));
        juce::ColourGradient grad (colours::accent, strip.getX(), strip.getCentreY(),
                                   colours::accentBright, strip.getRight(), strip.getCentreY(), false);
        g.setGradientFill (grad);
        g.fillRoundedRectangle (fill, 2.0f);

        bounds.removeFromLeft (6);
        g.setColour (colours::iceDim);
        g.setFont (branding::font (fonts::mono, 10.0f, juce::Font::plain));
        g.drawText (juce::String (db_, 1), bounds, juce::Justification::centredLeft, false);
    }
}
