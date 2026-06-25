#include "DriftLookAndFeel.h"

#include "Branding.h"

#include <BinaryData.h>

namespace drift
{
    DriftLookAndFeel::DriftLookAndFeel()
    {
        spaceGrotesk_ = juce::Typeface::createSystemTypefaceFor (
            BinaryData::SpaceGroteskVariable_ttf, BinaryData::SpaceGroteskVariable_ttfSize);
        inter_ = juce::Typeface::createSystemTypefaceFor (
            BinaryData::InterVariable_ttf, BinaryData::InterVariable_ttfSize);
        mono_ = juce::Typeface::createSystemTypefaceFor (
            BinaryData::JetBrainsMonoRegular_ttf, BinaryData::JetBrainsMonoRegular_ttfSize);

        setDefaultSansSerifTypeface (inter_);

        setColour (juce::ResizableWindow::backgroundColourId, branding::colours::bgBottom);
        setColour (juce::DocumentWindow::backgroundColourId,  branding::colours::bgBottom);
        setColour (juce::Label::textColourId,                 branding::colours::ice);
        setColour (juce::TextButton::buttonColourId,          branding::colours::surfaceFill);
        setColour (juce::TextButton::textColourOffId,         branding::colours::iceDim);
        setColour (juce::TextButton::textColourOnId,          branding::colours::accentBright);
    }

    juce::Typeface::Ptr DriftLookAndFeel::getTypefaceForFont (const juce::Font& font)
    {
        const auto name = font.getTypefaceName();

        if (name == branding::fonts::display) return spaceGrotesk_;
        if (name == branding::fonts::mono)    return mono_;
        if (name == branding::fonts::body)    return inter_;

        return inter_;
    }

    void DriftLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                             float sliderPos, float startAngle, float endAngle,
                                             juce::Slider&)
    {
        using namespace branding;

        const auto area = juce::Rectangle<int> (x, y, width, height).toFloat();
        const float diameter = juce::jmin (area.getWidth(), area.getHeight());
        const auto centre = area.getCentre();
        const float radius = diameter * 0.5f;
        const float ringThickness = juce::jmax (5.0f, diameter * 0.085f);
        const float trackRadius = radius - ringThickness * 0.5f - 1.0f;

        // 1) Outer track (unfilled portion).
        {
            juce::Path track;
            track.addCentredArc (centre.x, centre.y, trackRadius, trackRadius, 0.0f,
                                 startAngle, endAngle, true);
            g.setColour (colours::surfaceFill);
            g.strokePath (track, juce::PathStrokeType (ringThickness, juce::PathStrokeType::curved,
                                                       juce::PathStrokeType::rounded));
        }

        // 2) Filled portion — a faux conic gradient (accentDeep -> accentBright)
        // approximated with short arc segments.
        const float valueAngle = startAngle + sliderPos * (endAngle - startAngle);
        if (valueAngle - startAngle > 0.01f)
        {
            const int segments = juce::jmax (12, (int) ((valueAngle - startAngle) * 28.0f));
            for (int i = 0; i < segments; ++i)
            {
                const float t0 = (float) i       / (float) segments;
                const float t1 = (float) (i + 1) / (float) segments;
                const float a0 = startAngle + t0 * (valueAngle - startAngle);
                const float a1 = startAngle + t1 * (valueAngle - startAngle);

                const float mid = (t0 + t1) * 0.5f;
                const auto col = colours::accentDeep.interpolatedWith (colours::accentBright,
                                                                       juce::jmin (1.0f, mid * 1.1f));
                juce::Path seg;
                seg.addCentredArc (centre.x, centre.y, trackRadius, trackRadius, 0.0f, a0, a1, true);
                g.setColour (col);
                g.strokePath (seg, juce::PathStrokeType (ringThickness, juce::PathStrokeType::curved,
                                                         juce::PathStrokeType::rounded));
            }
        }

        // 3) Inner body — soft top-lit disc.
        const float innerR = radius - ringThickness - 4.0f;
        if (innerR > 2.0f)
        {
            const auto inner = juce::Rectangle<float> (innerR * 2.0f, innerR * 2.0f).withCentre (centre);
            juce::ColourGradient body (juce::Colour (0xff1b2733), centre.x, centre.y - innerR * 0.6f,
                                       juce::Colour (0xff0c1117), centre.x, centre.y + innerR, false);
            g.setGradientFill (body);
            g.fillEllipse (inner);

            g.setColour (juce::Colours::white.withAlpha (0.06f));
            g.drawEllipse (inner.reduced (0.5f), 1.0f);

            // 4) Tick mark at the value angle — accent, with a faint glow.
            const float tickLength = juce::jmax (8.0f, diameter * 0.12f);
            const float tickThickness = 2.0f;
            const float tickCentreRadius = innerR - tickLength * 0.5f - 4.0f;

            const juce::AffineTransform xf = juce::AffineTransform::rotation (valueAngle, centre.x, centre.y);
            const juce::Rectangle<float> tickRect (centre.x - tickThickness * 0.5f,
                                                   centre.y - tickCentreRadius - tickLength * 0.5f,
                                                   tickThickness, tickLength);

            juce::Path glow;
            glow.addRoundedRectangle (tickRect.expanded (1.5f), 2.0f);
            glow.applyTransform (xf);
            g.setColour (colours::accent.withAlpha (0.35f));
            g.fillPath (glow);

            juce::Path tick;
            tick.addRoundedRectangle (tickRect, 1.0f);
            tick.applyTransform (xf);
            g.setColour (colours::accent);
            g.fillPath (tick);
        }
    }

    void DriftLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                                 const juce::Colour&,
                                                 bool shouldDrawButtonAsHighlighted,
                                                 bool shouldDrawButtonAsDown)
    {
        using namespace branding;

        auto bounds = button.getLocalBounds().toFloat().reduced (0.5f);
        const float radius = bounds.getHeight() * 0.5f;
        const bool on = button.getToggleState();

        juce::Colour fill = on ? colours::accent.withAlpha (0.18f) : colours::surfaceFill;
        if (shouldDrawButtonAsDown)       fill = fill.brighter (0.12f);
        else if (shouldDrawButtonAsHighlighted) fill = fill.brighter (0.06f);

        g.setColour (fill);
        g.fillRoundedRectangle (bounds, radius);

        g.setColour (on ? colours::accent.withAlpha (0.65f) : colours::surfaceBorder);
        g.drawRoundedRectangle (bounds, radius, 1.0f);
    }
}
