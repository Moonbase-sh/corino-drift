#include "PluginProcessor.h"

#include "Licensing.h"
#include "ParamIDs.h"
#include "PluginEditor.h"

namespace drift
{
    using APVTS = juce::AudioProcessorValueTreeState;

    APVTS::ParameterLayout DriftAudioProcessor::createParameterLayout()
    {
        using Range = juce::NormalisableRange<float>;
        std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

        const auto pct = [] (const char* id, const char* name, float def)
        {
            return std::make_unique<juce::AudioParameterFloat> (
                juce::ParameterID { id, params::version }, name, Range { 0.0f, 100.0f, 0.1f }, def,
                juce::AudioParameterFloatAttributes().withLabel ("%"));
        };

        params.push_back (pct (params::density, "Density", 55.0f));

        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { params::pitch, params::version }, "Pitch",
            Range { -24.0f, 24.0f, 1.0f }, 0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("st")));

        {
            Range timeRange { 0.1f, 14.0f, 0.01f };
            timeRange.setSkewForCentre (3.0f);
            params.push_back (std::make_unique<juce::AudioParameterFloat> (
                juce::ParameterID { params::time, params::version }, "Time", timeRange, 4.0f,
                juce::AudioParameterFloatAttributes().withLabel ("s")));
        }

        params.push_back (pct (params::space, "Space", 60.0f));
        params.push_back (pct (params::mix,   "Mix",   100.0f));

        {
            Range rateRange { 0.01f, 10.0f, 0.01f };
            rateRange.setSkewForCentre (0.6f);
            params.push_back (std::make_unique<juce::AudioParameterFloat> (
                juce::ParameterID { params::modRate, params::version }, "Mod Rate", rateRange, 0.4f,
                juce::AudioParameterFloatAttributes().withLabel ("Hz")));
        }

        params.push_back (pct (params::modDepth, "Mod Depth", 35.0f));

        params.push_back (std::make_unique<juce::AudioParameterBool> (
            juce::ParameterID { params::freeze, params::version }, "Freeze", false));

        return { params.begin(), params.end() };
    }

    //==============================================================================
    DriftAudioProcessor::DriftAudioProcessor()
        : juce::AudioProcessor (BusesProperties()
              .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
              .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
          apvts_ (*this, nullptr, "DRIFT", createParameterLayout()),
          license_ (makeDriftActivationConfig())
    {
        // [moonbase] REQUIRED: start() loads + validates any stored license on a
        // background thread and updates licensedFlag() for the audio thread. The
        // editor shares this controller, so there's nothing to keep in sync.
        license_.start();
    }

    //==============================================================================
    void DriftAudioProcessor::prepareToPlay (double sampleRate, int)
    {
        gate_.prepare (sampleRate);
        gate_.reset (license_.licensedFlag().load()); // no fade-in on the first block if already licensed
    }

    void DriftAudioProcessor::releaseResources() {}

    bool DriftAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
    {
        const auto& out = layouts.getMainOutputChannelSet();
        if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
            return false;
        return out == layouts.getMainInputChannelSet();
    }

    void DriftAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
    {
        juce::ScopedNoDenormals noDenormals;

        // DRIFT is decorative — audio passes straight through. The only "DSP" is the
        // license gate: [moonbase] REQUIRED. LicenseGate reads the controller's
        // lock-free flag and fades to silence when unlicensed (back up when licensed),
        // so activating/deactivating mid-stream doesn't click.
        gate_.process (buffer.getArrayOfWritePointers(), buffer.getNumChannels(),
                       buffer.getNumSamples(), license_.licensedFlag().load());
    }

    double DriftAudioProcessor::getTailLengthSeconds() const
    {
        // DRIFT is a decorative pass-through — it produces no tail, so report 0
        // rather than the (inert) Time knob, which would make hosts render up to
        // 14 s of trailing silence. A real granular engine would return its tail.
        return 0.0;
    }

    //==============================================================================
    juce::AudioProcessorEditor* DriftAudioProcessor::createEditor()
    {
        return new DriftAudioProcessorEditor (*this);
    }

    void DriftAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
    {
        if (auto xml = apvts_.copyState().createXml())
            copyXmlToBinary (*xml, destData);
    }

    void DriftAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
    {
        if (auto xml = getXmlFromBinary (data, sizeInBytes))
        {
            if (xml->hasTagName (apvts_.state.getType()))
                apvts_.replaceState (juce::ValueTree::fromXml (*xml));
        }
    }
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new drift::DriftAudioProcessor();
}
