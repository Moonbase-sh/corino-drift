#pragma once

#include <memory>

#include <moonbase_licensing/moonbase_licensing.h>

#include <BinaryData.h>

namespace drift
{
    // The single place DRIFT's Moonbase licensing is configured. Both the
    // processor (headless source-of-truth controller) and the editor (the
    // branded activation overlay) build from this, so they target the same
    // tenant / product / license file.
    //
    // Targets the Corino demo tenant. The RSA public key is per-TENANT (it signs
    // every product's tokens), so it is the same key corino-halo embeds — DRIFT
    // just points at a different productId. To ship against a different tenant or
    // product, swap endpoint / productId / publicKey for the values from your
    // Moonbase dashboard (Actions → Implementation Guide).
    inline moonbase::juce_integration::ActivationConfig makeDriftActivationConfig()
    {
        using namespace moonbase::juce_integration;

        ActivationConfig config;

        //== Connection (Corino demo tenant) ===================================
        // [moonbase] REQUIRED: these three fields are the entire mandatory config.
        // Everything below (branding, trial, telemetry) is optional.
        config.endpoint  = "https://corino-demo.moonbase.sh";  // REQUIRED
        config.productId = "drift";                             // REQUIRED
        config.publicKey = R"(-----BEGIN RSA PUBLIC KEY-----
MIIBCgKCAQEAneqet9mvQJD5bXK7pn0HJPyRp7WGGoKJv3UDOr7x/EHHuE04yrtT
FqGNVn9uY5gvt+ONLuGU+JOycT8BKPqVzf5ftEBq5+n12qnLufAZmdelPnMZioQJ
OLhw/XZvdc7hzg0Coty0R28TL5AK4cXYfe/KCeqp7AENeDRhbXdVVQywVJ0PBiMU
1M/yf/S8tVJW0+02t5wkNUehNlu3SLjFbDfMzixsGf5JDbYC2rhgqBogJNe6kfoc
Hjb9s9hZ1CP8RXLrkP7tZn+D74DpSaCRLp/3Fja5AESHnldf45k4uDEVLZS6Pvrw
sIolM3PKMW4Vlm4150EvlIRoJ++oXWvQBwIDAQAB
-----END RSA PUBLIC KEY-----)";
        // applicationVersion intentionally left unset: ActivationConfig::toLicensingOptions()
        // auto-fills it from JucePlugin_VersionString in a plugin build, so telemetry
        // reports the real (release-overridable) bundle version with no wiring here.

        //== Branding / UI (all optional) ======================================
        config.productName      = "DRIFT";
        config.manufacturerName = "Corino";
        config.accent           = juce::Colour (0xff5fd4cf); // DRIFT teal
        config.overlayBackdrop  = true;  // render as a modal over the plugin editor

        config.strings.welcomeBody =
            "Suspend your sound in a tunable field of pitch, time and space. Unlock the "
            "full plugin through your Corino account, or take it for a spin first.";
        config.trialFeatures = {
            { "1,024-grain cloud engine" },
            { "Tails up to 14 seconds" },
            { "Built-in modulation" },
        };

        if (auto logo = juce::Drawable::createFromImageData (BinaryData::drift_svg, BinaryData::drift_svgSize))
            config.logo = std::shared_ptr<juce::Drawable> (std::move (logo));

        //== Telemetry / diagnostics ===========================================
        config.analytics.enabled = true;            // OS / CPU / JUCE version
        config.analytics.includeHostInfo = true;    // DAW host + plugin format (auto when juce_audio_processors is linked)
        config.metadata["app.surface"] = "plugin";
        config.onDiagnostic = [] (const juce::String& message)
        {
            juce::Logger::writeToLog ("[drift/activation] " + message);
        };

        return config;
    }
}
