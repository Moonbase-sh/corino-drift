#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <moonbase_licensing/moonbase_licensing.h>

namespace drift
{
    // A decorative pass-through: audio plays while licensed and fades to silence
    // when not. The processor owns the licensing controller, so gating works with
    // the editor closed; the editor shares it.
    class DriftAudioProcessor : public juce::AudioProcessor
    {
    public:
        DriftAudioProcessor();

        void prepareToPlay (double sampleRate, int samplesPerBlock) override;
        void releaseResources() override;
        bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
        void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

        juce::AudioProcessorEditor* createEditor() override;
        bool hasEditor() const override { return true; }

        const juce::String getName() const override { return JucePlugin_Name; }
        bool acceptsMidi() const override { return false; }
        bool producesMidi() const override { return false; }
        bool isMidiEffect() const override { return false; }
        double getTailLengthSeconds() const override;

        int getNumPrograms() override { return 1; }
        int getCurrentProgram() override { return 0; }
        void setCurrentProgram (int) override {}
        const juce::String getProgramName (int) override { return {}; }
        void changeProgramName (int, const juce::String&) override {}

        void getStateInformation (juce::MemoryBlock& destData) override;
        void setStateInformation (const void* data, int sizeInBytes) override;

        //== DRIFT-specific ====================================================
        juce::AudioProcessorValueTreeState& state() noexcept { return apvts_; }

        // Shared with the editor's activation overlay.
        moonbase::juce_integration::ActivationController& licensing() noexcept { return license_; }

    private:
        static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

        // [drift] decoration: inert parameters that drive the UI.
        juce::AudioProcessorValueTreeState apvts_;

        // [moonbase] REQUIRED: the licensing controller and a click-free audio gate.
        moonbase::juce_integration::ActivationController license_;
        moonbase::juce_integration::LicenseGate gate_;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DriftAudioProcessor)
    };
}
