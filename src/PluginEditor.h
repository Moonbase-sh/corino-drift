#pragma once

#include <memory>
#include <vector>

#include <juce_audio_processors/juce_audio_processors.h>
#include <moonbase_licensing/moonbase_licensing.h>

#include "DriftLookAndFeel.h"
#include "ui/DriftKnob.h"
#include "ui/GrainField.h"
#include "ui/MiniMeter.h"

namespace drift
{
    class DriftAudioProcessor;

    // The branded plugin face: DRIFT header, the animated grain field, the
    // (decorative) parameter knobs, and a "Manage License" button that opens the
    // module's built-in activation overlay. The overlay is the module's
    // ActivationComponent — we don't hand-build the activation UI.
    class DriftAudioProcessorEditor : public juce::AudioProcessorEditor
    {
    public:
        explicit DriftAudioProcessorEditor (DriftAudioProcessor&);
        ~DriftAudioProcessorEditor() override;

        void paint (juce::Graphics& g) override;
        void resized() override;

    private:
        using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
        using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

        DriftAudioProcessor& processor_;
        DriftLookAndFeel lnf_;

        ui::DriftKnob density_  { "Density",   "%"  };
        ui::DriftKnob pitch_    { "Pitch",     "st" };
        ui::DriftKnob time_     { "Time",      "s"  };
        ui::DriftKnob space_    { "Space",     "%"  };
        ui::DriftKnob mix_      { "Mix",       "%"  };
        ui::DriftKnob modRate_  { "Mod Rate",  "Hz" };
        ui::DriftKnob modDepth_ { "Mod Depth", "%"  };
        juce::TextButton freeze_ { "FREEZE" };
        juce::TextButton manage_ { "Manage License" };

        ui::GrainField field_;
        ui::MiniMeter inMeter_  { "IN",  0.62f, -8.0f };
        ui::MiniMeter outMeter_ { "OUT", 0.55f, -9.5f };

        std::vector<std::unique_ptr<SliderAttachment>> sliderAtts_;
        std::unique_ptr<ButtonAttachment> freezeAtt_;

        std::unique_ptr<moonbase::juce_integration::ActivationComponent> activation_;
        bool initialCheckSettled_ = false;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DriftAudioProcessorEditor)
    };
}
