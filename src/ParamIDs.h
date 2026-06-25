#pragma once

// Parameter identifiers shared by the processor (which creates the APVTS) and
// the editor / GrainField (which read them). They are decorative in this demo —
// real, automatable parameters that drive the UI but not the audio.
namespace drift::params
{
    // Version hint passed to juce::ParameterID — bump if a parameter's meaning
    // changes so hosts can migrate saved automation.
    inline constexpr int version = 1;

    inline constexpr const char* density  = "density";  // grain count / cloud thickness, 0..100 %
    inline constexpr const char* pitch    = "pitch";     // -24..+24 semitones
    inline constexpr const char* time     = "time";      // tail length, 0.1..14 s
    inline constexpr const char* space    = "space";     // width / spread, 0..100 %
    inline constexpr const char* mix      = "mix";       // dry/wet, 0..100 %
    inline constexpr const char* modRate  = "modRate";   // internal modulation rate, 0.01..10 Hz
    inline constexpr const char* modDepth = "modDepth";  // internal modulation depth, 0..100 %
    inline constexpr const char* freeze   = "freeze";    // suspend the field
}
