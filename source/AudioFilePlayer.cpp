/*
  ==============================================================================
    AudioFilePlayer.cpp - KitWizardAI
    Audio file loading and playback
  ==============================================================================
*/

#include "AudioFilePlayer.h"

AudioFilePlayer::AudioFilePlayer()
{
    formatManager.registerBasicFormats();
}

AudioFilePlayer::~AudioFilePlayer() = default;

void AudioFilePlayer::loadFile(const juce::File& file)
{
    reader.reset(formatManager.createReaderFor(file));
    
    if (reader)
    {
        sampleRate = reader->sampleRate;
        duration = reader->lengthInSamples / reader->sampleRate;
        
        audioBuffer.setSize(reader->numChannels, static_cast<int>(reader->lengthInSamples));
        reader->read(&audioBuffer, 0, static_cast<int>(reader->lengthInSamples), 0, true, true);
        
        generateWaveform();
    }
}

void AudioFilePlayer::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    sampleRateForPlay = static_cast<int>(sampleRate);
    samplesPerBlockForPlay = samplesPerBlock;
}

void AudioFilePlayer::releaseResources()
{
    reader.reset();
}

void AudioFilePlayer::generateWaveform()
{
    waveformData.clear();
    
    if (!isLoaded()) return;
    
    const int NUM_POINTS = 200;
    int samplesPerPoint = audioBuffer.getNumSamples() / NUM_POINTS;
    if (samplesPerPoint < 1) samplesPerPoint = 1;
    
    for (int i = 0; i < NUM_POINTS; ++i)
    {
        float sum = 0.0f;
        int startSample = i * samplesPerPoint;
        int endSample = std::min(startSample + samplesPerPoint, audioBuffer.getNumSamples());
        
        for (int s = startSample; s < endSample; ++s)
        {
            float val = 0.0f;
            for (int ch = 0; ch < audioBuffer.getNumChannels(); ++ch)
            {
                val += std::abs(audioBuffer.getReadPointer(ch)[s]);
            }
            val /= audioBuffer.getNumChannels();
            sum += val;
        }
        
        float avg = sum / (endSample - startSample);
        waveformData.push_back(avg);
    }
    
    // Normalize to 0-1 range
    float maxVal = 0.0f;
    for (float v : waveformData) if (v > maxVal) maxVal = v;
    if (maxVal > 0.0f)
    {
        for (float& v : waveformData) v /= maxVal;
    }
}