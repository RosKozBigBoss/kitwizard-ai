/*
  ==============================================================================
    PluginProcessor.h - KitWizardAI
    JUCE AudioProcessor implementation
  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "SampleAnalyzer.h"
#include "AudioFilePlayer.h"

class KitWizardAIProcessor : public juce::AudioProcessor,
                              public juce::ValueTree::Listener
{
public:
    KitWizardAIProcessor();
    ~KitWizardAIProcessor() override;

    //==============================================================================
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void processBlock(juce::AudioBuffer<double>&, juce::MidiBuffer&) override;

    //==============================================================================
    bool hasEditor() const override { return true; }
    juce::AudioProcessorEditor* createEditor() override;

    //==============================================================================
    const juce::String getName() const override { return "KitWizard AI"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    //==============================================================================
    int getNumParameters() override { return 0; }
    float getParameter(int index) override { return 0.0f; }
    void setParameter(int index, float newValue) override {}
    const juce::String getParameterName(int index) override { return {}; }
    const juce::String getParameterText(int index) override { return {}; }

    //==============================================================================
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Default"; }
    void changeProgramName(int, const juce::String&) override {}

    //==============================================================================
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int size) override;

    //==============================================================================
    // Custom methods
    void loadSampleFile(const juce::File& file);
    void analyzeCurrentSample();

    //==============================================================================
    // Public members for editor access
    SampleAnalyzer sampleAnalyzer;
    AudioFilePlayer audioFilePlayer;
    std::atomic<float> gain { 1.0f };

private:
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(KitWizardAIProcessor)

    juce::AudioBuffer<float> inputBuffer;
};