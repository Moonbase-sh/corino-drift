#pragma once

#include <juce_graphics/juce_graphics.h>

// DRIFT's visual identity. Where HALO runs warm (amber on umber), DRIFT runs
// cool: an aqua/teal accent suspended in a deep blue-black field — the "cloud
// of grains" sitting somewhere between reverb, delay and synthesis.
namespace drift::branding
{
    // Editor dimensions. Tall enough that the module's activation overlay (designed
    // ~660x600) renders at full size — so the trial feature list has room — rather
    // than scaling down to fit.
    inline constexpr int windowWidth  = 720;
    inline constexpr int windowHeight = 640;
    inline constexpr int headerHeight = 76;
    inline constexpr int fieldHeight  = 190;
    inline constexpr int footerHeight = 84;

    namespace colours
    {
        // Cool off-white foreground (#eef4f5).
        inline const juce::Colour ice       { 0xffeef4f5 };
        inline const juce::Colour iceDim     { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.80f) };
        inline const juce::Colour iceMuted   { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.58f) };
        inline const juce::Colour iceFaint   { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.38f) };
        inline const juce::Colour iceGhost   { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.18f) };

        // Background gradient stops — deep cool charcoal-blue.
        inline const juce::Colour bgTop      { 0xff0e1318 };
        inline const juce::Colour bgBottom   { 0xff070a0d };

        // Radial washes (cool teal high, deep indigo low).
        inline const juce::Colour tealGlow   { juce::Colour::fromFloatRGBA (0.20f, 0.78f, 0.74f, 0.22f) };
        inline const juce::Colour indigoDeep { juce::Colour::fromFloatRGBA (0.24f, 0.30f, 0.62f, 0.22f) };

        // DRIFT accent (aqua/teal).
        inline const juce::Colour accent       { 0xff5fd4cf };
        inline const juce::Colour accentBright { 0xff9ff0ea };
        inline const juce::Colour accentDeep   { 0xff2c8f8a };
        inline const juce::Colour accentUmber  { 0xff0c2b2a }; // bottom of the arc

        // Status dots.
        inline const juce::Colour licensed   { 0xff5fd48a }; // soft green
        inline const juce::Colour locked     { 0xffd98b6a }; // muted terracotta

        // Surface tints (panel separators / fills).
        inline const juce::Colour surfaceLine   { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.06f) };
        inline const juce::Colour surfaceFill   { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.04f) };
        inline const juce::Colour surfaceBorder { juce::Colour::fromFloatRGBA (1.0f, 1.0f, 1.0f, 0.08f) };
    }

    namespace fonts
    {
        inline const juce::String display { "Space Grotesk" };
        inline const juce::String mono    { "JetBrains Mono" };
        inline const juce::String body    { "Inter" };
    }

    // Small wrapper over the JUCE 8 FontOptions API (the old
    // juce::Font(name, height, style) constructor is deprecated).
    inline juce::Font font (const juce::String& typefaceName, float height,
                            int styleFlags = juce::Font::plain)
    {
        return juce::Font (juce::FontOptions (typefaceName, height, styleFlags));
    }

    // Paints the cool-dark DRIFT background into `bounds`.
    inline void paintFieldBackground (juce::Graphics& g, juce::Rectangle<int> bounds)
    {
        juce::ColourGradient base (colours::bgTop,    (float) bounds.getCentreX(), (float) bounds.getY(),
                                   colours::bgBottom, (float) bounds.getCentreX(), (float) bounds.getBottom(),
                                   false);
        g.setGradientFill (base);
        g.fillRect (bounds);

        auto radial = [&] (float cxPct, float cyPct, juce::Colour tint, float radiusFactor)
        {
            const float cx = bounds.getX() + bounds.getWidth()  * cxPct;
            const float cy = bounds.getY() + bounds.getHeight() * cyPct;
            const float r  = std::max (bounds.getWidth(), bounds.getHeight()) * radiusFactor;
            juce::ColourGradient grad (tint, cx, cy, tint.withAlpha (0.0f), cx + r, cy, true);
            g.setGradientFill (grad);
            g.fillRect (bounds);
        };

        radial (0.28f, -0.05f, colours::tealGlow,   0.75f);
        radial (0.80f,  1.05f, colours::indigoDeep, 0.65f);
    }
}
