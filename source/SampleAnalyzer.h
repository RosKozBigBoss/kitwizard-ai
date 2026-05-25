/*
  ==============================================================================
    SampleAnalyzer.h - KitWizardAI
    Real BPM and Key detection
  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include <vector>
#include <map>

class SampleAnalyzer
{
public:
    SampleAnalyzer();
    
    void analyze(const juce::AudioBuffer<float>* buffer);
    void reset();
    
    float getBPM() const;
    const juce::String& getKey() const;
    float getConfidence() const;
    
private:
    void detectBPM(const juce::AudioBuffer<float>* buffer);
    void detectKey(const juce::AudioBuffer<float>* buffer);
    
    float bpm = 0.0f;
    juce::String key = "Unknown";
    float confidence = 0.0f;
    
    std::vector<float> waveformPeaks;
};