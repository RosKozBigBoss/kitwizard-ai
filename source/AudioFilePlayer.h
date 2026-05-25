/*
  ==============================================================================
    AudioFilePlayer.h - KitWizardAI
    Audio file loading and playback with JUCE
  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include <vector>

class AudioFilePlayer
{
public:
    AudioFilePlayer();
    ~AudioFilePlayer();
    
    void loadFile(const juce::File& file);
    void prepareToPlay(double sampleRate, int samplesPerBlock);
    void releaseResources();
    
    bool isLoaded() const { return audioBuffer.getNumSamples() > 0; }
    
    const juce::AudioBuffer<float>* getAudioBuffer() const { return &audioBuffer; }
    
    double getDuration() const { return duration; }
    double getSampleRate() const { return sampleRate; }
    int getNumChannels() const { return audioBuffer.getNumChannels(); }
    
    const std::vector<float>& getWaveformData() const { return waveformData; }
    
private:
    void generateWaveform();
    
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReader> reader;
    juce::AudioBuffer<float> audioBuffer;
    
    double duration = 0.0;
    double sampleRate = 44100.0;
    int sampleRateForPlay = 44100;
    int samplesPerBlockForPlay = 512;
    
    std::vector<float> waveformData;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AudioFilePlayer)
};