/*
  ==============================================================================
    KitWizardAI - Main.cpp
    Main entry point for KitWizardAI VST3 plugin using JUCE
  ==============================================================================
*/

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "PluginEditor.h"

class KitWizardAIApplication : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override { return "KitWizard AI"; }
    const juce::String getApplicationVersion() override { return "1.0.0"; }
    bool moreThanOneInstanceAllowed() override { return false; }
    void initialise (const juce::String&) override {}
    void shutdown() override {}
};

START_JUCE_APPLICATION(KitWizardAIApplication)