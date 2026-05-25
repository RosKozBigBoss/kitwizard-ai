cmake_minimum_required(VERSION 3.22)

project(KitWizardAI VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE installation path
add_subdirectory(I:/daw-buddy/JUCE ${CMAKE_CURRENT_BINARY_DIR}/JUCE)

juce_add_plugin(KitWizardAI
    COMPANY_NAME "KitWizard AI"
    BUNDLE_ID "com.kitwizard.ai"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_AFTER_BUILD TRUE
    PLUGIN_TYPES VST3
    PRODUCT_NAME "KitWizard AI"
    FORMATS VST3 Standalone
)

target_sources(KitWizardAI PRIVATE
    Source/Main.cpp
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/SampleAnalyzer.cpp
    Source/AudioFilePlayer.cpp
)

target_compile_options(KitWizardAI PRIVATE -fpermissive)

target_compile_definitions(KitWizardAI
    PUBLIC
    JucePlugin_Build_VST=0
    JUCE_FORCE_USE_LEGACY_PARAM_IDS=1
    JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=1
)

target_include_directories(KitWizardAI PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Source")

target_link_libraries(KitWizardAI
    PRIVATE
    juce::juce_audio_processors
    juce::juce_audio_utils
    juce::juce_gui_basics
    juce::juce_dsp
)