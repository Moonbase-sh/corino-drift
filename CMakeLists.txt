cmake_minimum_required(VERSION 3.22)

# Overridable at configure time so releases carry the tag's version into the
# actual bundle (the release workflow passes -DDRIFT_VERSION=<tag>). It feeds
# project() -> PROJECT_VERSION -> juce_add_plugin VERSION -> JucePlugin_VersionString.
set(DRIFT_VERSION "1.0.0" CACHE STRING "DRIFT version (major.minor.patch)")

project(DRIFT VERSION ${DRIFT_VERSION} LANGUAGES C CXX)

# [moonbase] REQUIRED (macOS): the moonbase_licensing module ships an Objective-C++
# translation unit (moonbase_licensing.mm) for its Security.framework crypto backend,
# so Apple builds need the Obj-C / Obj-C++ languages enabled.
if(APPLE)
    enable_language(OBJC OBJCXX)
endif()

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
# JUCE 8 via FetchContent (matches the moonbase_licensing module + corino-halo).
# Must be made available BEFORE juce_add_module — the module registration calls
# juce_add_module(), which needs JUCE's CMake API loaded.
include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.4
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(JUCE)

#==============================================================================
# [moonbase] REQUIRED: the Moonbase licensing JUCE module, fetched (like JUCE and
# corino-halo) rather than vendored as a git submodule — so a plain `git clone`
# is the whole setup. SOURCE_SUBDIR points at a directory with no CMakeLists.txt,
# so FetchContent_MakeAvailable POPULATES the repo but does NOT add_subdirectory
# moonbase-cpp's root CMake — that root exposes the SDK's OpenSSL/CURL interface
# target, which we deliberately avoid. We consume ONLY the self-contained module
# (native OS crypto + JUCE WebInputStream transport + vendored nlohmann/json).
FetchContent_Declare(moonbase_cpp
    GIT_REPOSITORY https://github.com/Moonbase-sh/moonbase-cpp.git
    GIT_TAG        2c434a6662e2878904f3bbff311155a2b4a03d14  # main; PR #14 (the JUCE module) merged
    GIT_SHALLOW    FALSE        # an arbitrary SHA (not a tag) can't be shallow-fetched reliably
    SOURCE_SUBDIR  modules)     # no CMakeLists there -> populate only, skip the SDK root CMake
FetchContent_MakeAvailable(moonbase_cpp)
juce_add_module(${moonbase_cpp_SOURCE_DIR}/modules/moonbase_licensing)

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
    VST3_CATEGORIES           Fx
    AU_MAIN_TYPE              kAudioUnitType_Effect
    VERSION                   "${PROJECT_VERSION}")

# [drift] decoration: bundled typefaces + brand mark -> BinaryData:: (a separate
# namespace from the module's own vendored assets, so there is no collision). The
# data target must be position-independent so it can link into the shared VST3 / AU.
# None of this is needed for licensing.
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

target_compile_definitions(DRIFT PRIVATE
    JUCE_USE_CURL=0             # [moonbase] REQUIRED: the module ships its own JUCE WebInputStream transport
    JUCE_WEB_BROWSER=0          # [drift] we have no WebBrowserComponent
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_REPORT_APP_USAGE=0)

target_link_libraries(DRIFT PRIVATE
    moonbase_licensing                  # [moonbase] REQUIRED: brings juce_core/events/data_structures/graphics/gui_basics/animation transitively
    juce::juce_audio_processors         # [moonbase] also lights up host/format telemetry in the module
    DriftAssets                         # [drift] bundled fonts + logo
    juce::juce_audio_utils              # [drift] plugin editor conveniences
    juce::juce_gui_extra                # [drift]
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags
    juce::juce_recommended_lto_flags)
