#pragma once

#include <vector>

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

namespace drift::ui
{
    // The signature DRIFT visual: a suspended cloud of grains that drifts inside
    // a tunable field. It reads the (decorative) plugin parameters live so the
    // knobs feel connected — density thickens the cloud, modRate/modDepth set the
    // drift, time softens the grains into longer tails, space widens the spread,
    // pitch tints it, and Freeze suspends the motion.
    class GrainField : public juce::Component,
                       private juce::Timer
    {
    public:
        explicit GrainField (juce::AudioProcessorValueTreeState& apvts);
        ~GrainField() override;

        void paint (juce::Graphics& g) override;

    private:
        void timerCallback() override;

        struct Grain
        {
            float u, v;     // normalised home position in [0,1]
            float phase;    // drift phase offset
            float speed;    // per-grain drift speed multiplier
            float size;     // base radius in px
            float alpha;    // base opacity
        };

        // Cached parameter atomics (owned by the APVTS, valid for its lifetime).
        // Read with ->load() each frame instead of a per-frame string lookup.
        const std::atomic<float>* density_;
        const std::atomic<float>* space_;
        const std::atomic<float>* modDepth_;
        const std::atomic<float>* modRate_;
        const std::atomic<float>* time_;
        const std::atomic<float>* pitch_;
        const std::atomic<float>* freeze_;

        std::vector<Grain> grains_;
        float t_ = 0.0f;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GrainField)
    };
}
