#include "GrainField.h"

#include "../Branding.h"
#include "../ParamIDs.h"

#include <cmath>

namespace drift::ui
{
    namespace
    {
        constexpr int   kGrainCount = 1024; // "shreds incoming audio into a cloud of 1,024 grains"
        constexpr float kFrameDt    = 1.0f / 30.0f;

        float load (const std::atomic<float>* p) noexcept { return p != nullptr ? p->load() : 0.0f; }
    }

    GrainField::GrainField (juce::AudioProcessorValueTreeState& apvts)
        : density_  (apvts.getRawParameterValue (params::density)),
          space_    (apvts.getRawParameterValue (params::space)),
          modDepth_ (apvts.getRawParameterValue (params::modDepth)),
          modRate_  (apvts.getRawParameterValue (params::modRate)),
          time_     (apvts.getRawParameterValue (params::time)),
          pitch_    (apvts.getRawParameterValue (params::pitch)),
          freeze_   (apvts.getRawParameterValue (params::freeze))
    {
        setInterceptsMouseClicks (false, false);

        juce::Random rng (0x6472'6966); // 'drif' — deterministic cloud
        grains_.reserve (kGrainCount);
        for (int i = 0; i < kGrainCount; ++i)
        {
            Grain grain;
            grain.u     = rng.nextFloat();
            // Bias toward the centre line so the cloud reads as a band.
            grain.v     = 0.5f + (rng.nextFloat() - 0.5f) * (rng.nextFloat() * 0.9f + 0.1f);
            grain.phase = rng.nextFloat() * juce::MathConstants<float>::twoPi;
            grain.speed = 0.4f + rng.nextFloat() * 1.4f;
            grain.size  = 0.6f + rng.nextFloat() * 1.8f;
            grain.alpha = 0.10f + rng.nextFloat() * 0.55f;
            grains_.push_back (grain);
        }

        startTimerHz (30);
    }

    GrainField::~GrainField() { stopTimer(); }

    void GrainField::timerCallback()
    {
        const bool frozen = load (freeze_) > 0.5f;
        if (! frozen)
        {
            const float rate = load (modRate_); // 0.01..10 Hz
            t_ += kFrameDt * (0.15f + rate * 0.55f);
        }
        repaint();
    }

    void GrainField::paint (juce::Graphics& g)
    {
        using namespace branding;

        const auto bounds = getLocalBounds().toFloat();
        const float w = bounds.getWidth();
        const float h = bounds.getHeight();
        const float cy = bounds.getCentreY();

        // Live (decorative) parameter reads.
        const float density01  = juce::jlimit (0.0f, 1.0f, load (density_)  / 100.0f);
        const float space01    = juce::jlimit (0.0f, 1.0f, load (space_)    / 100.0f);
        const float modDepth01 = juce::jlimit (0.0f, 1.0f, load (modDepth_) / 100.0f);
        const float timeSec    = load (time_);                          // 0.1..14
        const float pitch01    = juce::jlimit (0.0f, 1.0f, (load (pitch_) + 24.0f) / 48.0f);

        const float driftAmp  = 3.0f + 34.0f * modDepth01;
        const float sizeScale = 0.7f + juce::jmin (1.0f, timeSec / 14.0f) * 1.7f;
        const float spread    = 0.30f + 0.65f * space01;
        const auto  tint       = colours::accent.interpolatedWith (colours::accentBright, pitch01);

        const int visible = juce::jlimit (1, (int) grains_.size(),
                                          (int) (grains_.size() * (0.18f + 0.82f * density01)));
        const float globalAlpha = 0.35f + 0.65f * density01;

        // Faint centre-line haze to seat the cloud in its field.
        {
            juce::ColourGradient haze (tint.withAlpha (0.06f * globalAlpha), bounds.getCentreX(), cy,
                                       tint.withAlpha (0.0f), bounds.getCentreX(), bounds.getY(), true);
            g.setGradientFill (haze);
            g.fillRect (bounds);
        }

        for (int i = 0; i < visible; ++i)
        {
            const auto& grain = grains_[(size_t) i];

            const float dx = std::sin (t_ * grain.speed + grain.phase) * driftAmp;
            const float dy = std::cos (t_ * grain.speed * 0.7f + grain.phase * 1.3f) * driftAmp * 0.55f;

            const float x = grain.u * w + dx;
            const float y = cy + (grain.v - 0.5f) * h * spread + dy;

            const float r = grain.size * sizeScale;
            const float a = juce::jlimit (0.0f, 1.0f, grain.alpha * globalAlpha);

            // Soft grain: a faint halo around a brighter core.
            g.setColour (tint.withAlpha (a * 0.35f));
            g.fillEllipse (x - r * 1.9f, y - r * 1.9f, r * 3.8f, r * 3.8f);
            g.setColour (tint.withAlpha (a));
            g.fillEllipse (x - r, y - r, r * 2.0f, r * 2.0f);
        }
    }
}
