cmake_minimum_required(VERSION 3.22)

project(GranularAudio VERSION 0.1.0)

include(FetchContent)

set(JUCE_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(JUCE_BUILD_EXTRAS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.10
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(GranularAudioFX
    COMPANY_NAME "GranularAudio"
    BUNDLE_ID "com.granularaudio.fx"
    PLUGIN_MANUFACTURER_CODE GrAu
    PLUGIN_CODE GrFx
    PRODUCT_NAME "GranularAudio FX"
    FORMATS VST3
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_add_plugin(GranularAudioInstrument
    COMPANY_NAME "GranularAudio"
    BUNDLE_ID "com.granularaudio.instrument"
    PLUGIN_MANUFACTURER_CODE GrAu
    PLUGIN_CODE GrIn
    PRODUCT_NAME "GranularAudio Instrument"
    FORMATS VST3
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

set(GRANULAR_AUDIO_SOURCES
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

set(GRANULAR_AUDIO_HEADERS
    Source/PluginProcessor.h
    Source/PluginEditor.h
)

foreach(plugin_target IN ITEMS GranularAudioFX GranularAudioInstrument)
    target_sources(${plugin_target}
        PRIVATE
            ${GRANULAR_AUDIO_SOURCES}
            ${GRANULAR_AUDIO_HEADERS}
    )

    target_compile_features(${plugin_target} PRIVATE cxx_std_17)

    target_compile_definitions(${plugin_target}
        PUBLIC
            JUCE_WEB_BROWSER=0
            JUCE_USE_CURL=0
            JUCE_VST3_CAN_REPLACE_VST2=0
    )

    target_link_libraries(${plugin_target}
        PRIVATE
            juce::juce_audio_utils
            juce::juce_recommended_config_flags
            juce::juce_recommended_lto_flags
            juce::juce_recommended_warning_flags
    )
endforeach()
