#pragma once

#include <memory>

#include <moonbase_licensing/moonbase_licensing.h>

#include <BinaryData.h>

namespace drift
{
    // DRIFT's licensing config, shared by the processor and the editor.
    // To use your own tenant, swap endpoint / productId / keySet.
    inline moonbase::juce_integration::ActivationConfig makeDriftActivationConfig()
    {
        using namespace moonbase::juce_integration;

        ActivationConfig config;

        //== Connection (Corino demo tenant) ===================================
        // [moonbase] REQUIRED: these three fields. Everything below is optional.
        config.endpoint  = "https://corino-demo.moonbase.sh";
        config.productId = "drift";

        // The tenant's license keys (JWK Set), from
        // https://corino-demo.moonbase.sh/api/key/jwks/licenses
        config.keySet    = R"({
  "keys": [
    {
      "kty": "RSA", "use": "sig", "alg": "RS256",
      "kid": "od8uIT4PWXo08ckGOazKAvb4UqjXPqr1sMGco3gjwQs",
      "n": "neqet9mvQJD5bXK7pn0HJPyRp7WGGoKJv3UDOr7x_EHHuE04yrtTFqGNVn9uY5gvt-ONLuGU-JOycT8BKPqVzf5ftEBq5-n12qnLufAZmdelPnMZioQJOLhw_XZvdc7hzg0Coty0R28TL5AK4cXYfe_KCeqp7AENeDRhbXdVVQywVJ0PBiMU1M_yf_S8tVJW0-02t5wkNUehNlu3SLjFbDfMzixsGf5JDbYC2rhgqBogJNe6kfocHjb9s9hZ1CP8RXLrkP7tZn-D74DpSaCRLp_3Fja5AESHnldf45k4uDEVLZS6PvrwsIolM3PKMW4Vlm4150EvlIRoJ--oXWvQBw",
      "e": "AQAB"
    },
    {
      "kty": "AKP", "use": "sig", "alg": "ML-DSA-65-ES384",
      "kid": "bdNTsp-zlVfwjTbCuiWkPCE6Bvco-K21f8Z8VZU4sTc",
      "pub": "p4i4QnX77yD3PyF6f0LS3Hka5QfNthBZMKCXViHk_grZl_oymN_TDSZYOIAkL6J3rC_8t6mwKxHTWaahifktjY0s_2L9s6bPEHnX872Nxlxdw0lordPOPa5MmxRORWsmJLmDXPEj8goAyyko8KR9Ce1-ykmV3azw8jKu0G350xmJtnNpwHrAxkXJls-gfL9gs9UVeeJxppUGa4SFEEp_c9cR9OOzZb2h71J4rZmfRzGdJReN9mqwMF95KEDGW6lR1_Z2m_l59stHI4xbzFbOl12Is4ZshoY9QkcRCAcmCTCaxz-wbRKwx7vA6AcD9CDWmWUL8wlLoU5cFKmD285OoNK1_U2TjoWKwIPVzmnhDuERbN7MY9Ml68dopYNfwPkkqcRBcVQBYt_q_ZdFN2rph8DGlT2jUnoDkiQ_euETjrOR0_GkIJqzSFvekVdXAyxVO8f7kgjPplkXVOxXXhyTOJdOKkZT2dFnmYTp2dcsDNlQD15vPpKCki-Mv-_N1fEW3VMAilJ_vO8_2Qv83CUbk7fY8XsyTKdI9G0Vu4d99o2YlHLBHo1UX-9bCIAl8bVIp56IyUDMiIYNbhMU5LpbdtLDlm3sYaVd9zcL4anoVXfp5EJY6So6zxmlqVdt_nzPpQwyWWYE07fykBsgkaerIXwrm-s2jB5pcPi_Vu5EriulG5BftxOHhTLJxNjEcsJYTDJb2yapGLJnoarHUNuaHV5CNl312RxA3POMA1v5Kx9425BIi6QThTUC68dogFv7KZ4ltusf6iEr1MAm30F1vzX9AEVBm1FD8Q3rWNHtLTdBCYdCQJ7kNSulzrImORrY70jSe5aiiQzPjVywPQhEOzV7_Sav1A8pjnfZykYEr6ZzvEZGN5L9K7317kydKpelpujIxfkUTYegEL8QBRdntXG6ogRymMkflutB1nCsamrK7Kc7hvstoGLKfP3V0ueH9lNLC7LC3oonegDULedS-XniyLASwZT0f3LQO0zyZ_9DMgaTBilewcn7esABUSU8marbpti2c8xuWDWmerHZJcgKHeq8NdPFEkFOYGp7XqdN5uqajehyg0Ar_Fe9aRPaCcSTiYAmtONFagswx_ry3fgZpjoxNCxvRkBNhMRuDlqrpQVnUPC3l6CG7nJ5m7SxbgO-Dwx3U0cu2hjlWaAFGZNWwm6kWANdN50LV28stKe7D1zsPijHQmUvQFi356SynL8WohTCe4lbzDXe2XNN2zkzhK-qERj0L9jHF8kjcR_e2wLQ4LL10Y1j1Z4x0vQMOy43CPUS3mjwcmjcGQflH_bp497Sr49J4qcAIZI0u2Ck9GUSgOHsRL-tj9UR6iOmpIrXuYlNQZ0R2KZnkBmUw8PvzQyD9vRP1_EVE9QX09k-5_c2IhWba1iE89jnQWlHw6BtdNfPgQRGuyjvUpBWad2kO2qgwnrNUUnKDlEktn7iyK0eWaI-PAMAkxgrAUWDEes5RVv6oPXUk4Te-gNYqXc31f27U-Hp-KUOtSU_BpNWoDdOG97a1_NnQl2MqWYKpVU_XJkDdRDZw8Gj0-lv0AH5OdmeyQxWeMte6Vob7kz3P2Sc197XY-B-YxbkJhgDodDGissygEkpGrjA0nPwJSufN62rGCVA0AQllx4oNehYXDmweynCWSAzeGmejk00ofQ45irWBnx_aU7VGKMrpWI0ea_5OTDBBio4K2HXcwmuy54tG5fwjW6nvxLtL0sBCz2GeZP6sc4PNCS1t6nfPHueLWe_HJqxBUH3ItWiAJkVPE7Y5wNYT_3ezhMPetT9kbZ17PHNVguI8wY_4zKypCbDITq-f7Jy9ZA1PfyE7YMGk04XxeZklBDzzkGn7d6SDLGHic1ABz226LVbi4rYfe84GiWl2dRm4hVxC89BGxg-gRoLBs_g067ItqpDOcr1u8s7FiG9AltM6SPfeAKJB7LjynFwjP3rpJKhm9oDg_T6Nc1tzcefb_fZwgssYMS96dPA6SBgx-IJK6ILWOz15FqCM7jawhh7dfT5jxcfyxhJO-nrDreOqDNiSG9oo-5JpJTfkSZSJDQNyrZQVNJ5L-z8FUP4-W02MzwwnRThLJZmOjSVqe0LFlzTXxUO_A-tLz_r-3CjoQa7QXM5Auce-Y60giry0oY7iYwJVqIKjYI2ItXQqVedlBv1zXqCyza4j7tUCUM_fxV-xFcYLDXNg19gaTH1EE4dwDObfF2HDeThN85wq_Xr_vK-Z2bgmp11IwZVPJ-jPiwtLC8iEPOOJJozeN0FMxyxFNoXumrUDsJz3Jmlw8WooMO5b0etgCZ7dBg7u4M-dj-UeoUd1fRhd5BPeQWEu8-q1UwckyrAQ6GtR9C61OKnuiNq4VVv9P3R4u_OITOmZ6QFlR3jsusU0GaIog7MJSmCtUHTwQ5Cvk2SzkzFJHp9Xpqa6P8Bwf_161GgftEZBYOvWwR2oIVLKvs9KVaJ5-sU0ZgesZK_Gv7JAS2dJ36x44VSM6rGQDB81hvTsZXYkix1gtHilNuQE7SMUQ6FnUNZszdv-KvWv_5je3QLGgiwfiadfw4G7KJcP_cKigyerWdvn1LT3ygvnRs7gG2CKQFnIZSDx59SPSsE_mpljGNPrT5dO3R3yYXh9Ro_LPFnYqi4pIXdI46nDFtRvO6p9v7c9wU20HT0rgD99ZPLqnVjtm58wSeDT41ryGNw-er58SEj9hZCPDALaAImIzUyAzbOQ4BxebtJnHYe"
    }
  ]
})";
        // applicationVersion is left unset: plugins default it to JucePlugin_VersionString.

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
        config.analytics.includeHostInfo = true;    // DAW host + plugin format
        config.metadata["app.surface"] = "plugin";
        config.onDiagnostic = [] (const juce::String& message)
        {
            juce::Logger::writeToLog ("[drift/activation] " + message);
        };

        return config;
    }
}
