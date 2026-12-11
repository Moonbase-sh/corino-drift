cmake_minimum_required(VERSION 3.22)

# The release workflow passes -DDRIFT_VERSION=<tag>, which becomes JucePlugin_VersionString.
set(DRIFT_VERSION "1.0.0" CACHE STRING "DRIFT version (major.minor.patch)")

# [moonbase] REQUIRED: C, for the module's bundled ML-DSA verifier (a .c file).
# Don't enable OBJC/OBJCXX: it isn't needed, and it strips JUCE's hidden symbol
# visibility from every .mm file in the plugin.
project(DRIFT VERSION ${DRIFT_VERSION} LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS deployment target")

# Static MSVC runtime so the VST3/Standalone don't need vc_redist. Must be set
# before any target is created.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

#==============================================================================
# JUCE 8. Must come before moonbase-cpp, which registers its module with juce_add_module().
include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.4
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(JUCE)

#==============================================================================
# [moonbase] REQUIRED: the licensing module. MOONBASE_JUCE_MODULE_ONLY adds just the
# moonbase_licensing target (no core SDK, no OpenSSL/CURL lookups).
FetchContent_Declare(moonbase_cpp
    GIT_REPOSITORY https://github.com/Moonbase-sh/moonbase-cpp.git
    GIT_TAG        v4.18.0
    GIT_SHALLOW    TRUE)
set(MOONBASE_JUCE_MODULE_ONLY ON)
FetchContent_MakeAvailable(moonbase_cpp)

#==============================================================================
# The plugin. AU only generates on Apple.
set(DRIFT_FORMATS VST3 Standalone)
if(APPLE)
    list(APPEND DRIFT_FORMATS AU)
endif()

juce_add_plugin(DRIFT
    PRODUCT_NAME              "DRIFT"
    COMPANY_NAME              "Corino"
    COMPANY_COPYRIGHT         "Corino"
    BUNDLE_ID                 "sh.corino.drift"
    PLUGIN_MANUFACTURER_CODE  "Crno"
    PLUGIN_CODE               "Drft"
    FORMATS                   ${DRIFT_FORMATS}
    IS_SYNTH                  FALSE
    NEEDS_MIDI_INPUT          FALSE
    NEEDS_MIDI_OUTPUT         FALSE
    IS_MIDI_EFFECT            FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD   TRUE
    NEEDS_CURL                TRUE      # [moonbase] REQUIRED on Linux, where JUCE does HTTPS through libcurl
    VST3_CATEGORIES           Fx
    AU_MAIN_TYPE              kAudioUnitType_Effect
    VERSION                   "${PROJECT_VERSION}")

# [drift] decoration: bundled fonts + logo, compiled position-independent so they
# can link into the shared VST3 / AU.
juce_add_binary_data(DriftAssets SOURCES
    resources/fonts/SpaceGrotesk-Variable.ttf
    resources/fonts/Inter-Variable.ttf
    resources/fonts/JetBrainsMono-Regular.ttf
    resources/logo/drift.svg)
set_target_properties(DriftAssets PROPERTIES POSITION_INDEPENDENT_CODE TRUE)

target_sources(DRIFT PRIVATE
    src/PluginProcessor.cpp
    src/PluginEditor.cpp
    src/DriftLookAndFeel.cpp
    src/ui/DriftKnob.cpp
    src/ui/GrainField.cpp
    src/ui/MiniMeter.cpp)

target_include_directories(DRIFT PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# [moonbase] REQUIRED: leave JUCE_USE_CURL on (the default). The module won't build
# on Linux without it.
target_compile_definitions(DRIFT PRIVATE
    JUCE_WEB_BROWSER=0          # [drift] we have no WebBrowserComponent
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_REPORT_APP_USAGE=0)

target_link_libraries(DRIFT PRIVATE
    moonbase_licensing                  # [moonbase] REQUIRED
    juce::juce_audio_processors         # [moonbase] enables host/format telemetry in the module
    DriftAssets                         # [drift] bundled fonts + logo
    juce::juce_audio_utils              # [drift]
    juce::juce_gui_extra                # [drift]
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags
    juce::juce_recommended_lto_flags)
