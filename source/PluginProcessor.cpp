/*
  ==============================================================================
    PluginProcessor.cpp - KitWizardAI
    JUCE AudioProcessor implementation
  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.cpp"

KitWizardAIProcessor::KitWizardAIProcessor()
{
    // No parameters - using direct gain control via atomic
}

KitWizardAIProcessor::~KitWizardAIProcessor() = default;

void KitWizardAIProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    inputBuffer.setSize(getTotalNumInputChannels(), samplesPerBlock);
    audioFilePlayer.prepareToPlay(sampleRate, samplesPerBlock);
}

void KitWizardAIProcessor::releaseResources()
{
    audioFilePlayer.releaseResources();
}

void KitWizardAIProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    // Clear output buffer
    buffer.clear();

    // If no sample loaded, just return silence
    if (!audioFilePlayer.isLoaded())
        return;

    auto gainValue = gain.load();

    // Get audio from file player
    auto* reader = audioFilePlayer.getAudioBuffer();
    if (!reader || reader->getNumSamples() == 0)
        return;

    // Get sample info
    int numSamples = reader->getNumSamples();
    int numChannels = reader->getNumChannels();
    int samplesToCopy = juce::jmin(numSamples, buffer.getNumSamples());

    // Mix sample into output buffer
    for (int ch = 0; ch < juce::jmin(numChannels, buffer.getNumChannels()); ++ch)
    {
        auto* src = reader->getReadPointer(ch);
        auto* dst = buffer.getWritePointer(ch);
        for (int i = 0; i < samplesToCopy; ++i)
        {
            dst[i] += src[i] * gainValue;
        }
    }

    // If source has more channels than output, mix them down
    if (numChannels > buffer.getNumChannels())
    {
        for (int i = buffer.getNumChannels(); i < numChannels; ++i)
        {
            auto* src = reader->getReadPointer(i);
            auto* dst = buffer.getWritePointer(0);
            for (int j = 0; j < samplesToCopy; ++j)
                dst[j] += src[j] * gainValue * 0.5f;
        }
    }
}

void KitWizardAIProcessor::processBlock(juce::AudioBuffer<double>&, juce::MidiBuffer&)
{
    // Double precision - not implemented for simplicity
}

juce::AudioProcessorEditor* KitWizardAIProcessor::createEditor()
{
    return new KitWizardAIEditor(*this);
}

void KitWizardAIProcessor::getStateInformation(juce::MemoryBlock& data)
{
    // Serialize state
}

void KitWizardAIProcessor::setStateInformation(const void* data, int size)
{
    // Deserialize state
}

void KitWizardAIProcessor::loadSampleFile(const juce::File& file)
{
    audioFilePlayer.loadFile(file);
    analyzeCurrentSample();
}

void KitWizardAIProcessor::analyzeCurrentSample()
{
    if (audioFilePlayer.isLoaded())
    {
        auto* buffer = audioFilePlayer.getAudioBuffer();
        if (buffer)
        {
            sampleAnalyzer.analyze(buffer);
        }
    }
}

//==============================================================================
// JUCE VST3 Entry Point
//==============================================================================
juce::AudioProcessor* createPluginFilter()
{
    return new KitWizardAIProcessor();
}