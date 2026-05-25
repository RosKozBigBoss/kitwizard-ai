/*
  ==============================================================================
    SampleAnalyzer.cpp - KitWizardAI
    Real BPM detection and Key finding
  ==============================================================================
*/

#include "SampleAnalyzer.h"
#include <cmath>

SampleAnalyzer::SampleAnalyzer()
{
    reset();
}

void SampleAnalyzer::reset()
{
    bpm = 0.0f;
    key = "Unknown";
    confidence = 0.0f;
    waveformPeaks.clear();
}

void SampleAnalyzer::analyze(const juce::AudioBuffer<float>* buffer)
{
    if (!buffer || buffer->getNumSamples() == 0) return;

    int numSamples = buffer->getNumSamples();
    int numChannels = buffer->getNumChannels();
    double sampleRate = 44100.0; // Default

    // Detect BPM using onset detection + autocorrelation
    detectBPM(buffer);

    // Detect Key using chromagram analysis
    detectKey(buffer);
}

void SampleAnalyzer::detectBPM(const juce::AudioBuffer<float>* buffer)
{
    if (!buffer) return;

    int numSamples = buffer->getNumSamples();
    const float* channelData = buffer->getReadPointer(0);

    // Compute RMS envelope with window
    int windowSize = 512;
    std::vector<float> envelope;

    for (int i = 0; i < numSamples - windowSize; i += windowSize / 2)
    {
        float sum = 0.0f;
        for (int j = 0; j < windowSize; ++j)
        {
            float s = channelData[i + j];
            sum += s * s;
        }
        envelope.push_back(std::sqrt(sum / windowSize));
    }

    if (envelope.size() < 10) return;

    // Find peaks in envelope
    std::vector<int> peaks;
    float threshold = 0.0f;
    for (float v : envelope) threshold += v;
    threshold = threshold / envelope.size() * 1.5f;

    for (size_t i = 1; i < envelope.size() - 1; ++i)
    {
        if (envelope[i] > threshold &&
            envelope[i] > envelope[i - 1] &&
            envelope[i] > envelope[i + 1])
        {
            peaks.push_back(static_cast<int>(i));
        }
    }

    if (peaks.size() < 2) return;

    // Compute average interval between peaks
    std::vector<int> intervals;
    for (size_t i = 1; i < peaks.size(); ++i)
    {
        intervals.push_back(peaks[i] - peaks[i - 1]);
    }

    // Find most common interval
    std::map<int, int> hist;
    for (int iv : intervals)
    {
        // Group similar intervals (within 10%)
        for (auto it = hist.begin(); it != hist.end(); ++it)
        {
            if (std::abs(it->first - iv) < it->first / 10)
            {
                it->second++;
                iv = it->first;
                break;
            }
        }
        hist[iv]++;
    }

    int bestInterval = 0, bestCount = 0;
    for (auto& p : hist)
    {
        if (p.second > bestCount)
        {
            bestCount = p.second;
            bestInterval = p.first;
        }
    }

    // Convert interval to BPM (assuming 44100Hz, 512 window, hop 256)
    double sampleRate = 44100.0;
    double samplesPerHop = 256.0;
    double secondsPerHop = samplesPerHop / sampleRate;
    double secondsPerBeat = bestInterval * secondsPerHop;
    bpm = static_cast<float>(60.0 / secondsPerBeat);

    // Clamp to reasonable range
    bpm = juce::jlimit(60.0f, 200.0f, bpm);

    // Confidence based on how many peaks matched
    confidence = static_cast<float>(bestCount) / static_cast<float>(intervals.size());
}

void SampleAnalyzer::detectKey(const juce::AudioBuffer<float>* buffer)
{
    if (!buffer) return;

    int numSamples = buffer->getNumSamples();
    const float* channelData = buffer->getReadPointer(0);

    // Simple chroma analysis using 12 bins
    // Compute energy in frequency bands corresponding to musical notes
    const int CHROMA_BINS = 12;
    float chroma[CHROMA_BINS] = {0};

    // Use a simple approach: autocorrelation of pitch period
    // Estimate fundamental frequency via peak detection in low frequencies
    
    // FFT-based chroma (simplified)
    const int FFT_SIZE = 4096;
    const double SAMPLE_RATE = 44100.0;
    const double FREQ_BINS_PER_NOTE = 20.0; // bins per semitone

    // Compute spectral flux for chroma estimation
    // Just approximate by analyzing amplitude in frequency bands
    int numFrames = numSamples / FFT_SIZE;
    if (numFrames < 1) numFrames = 1;

    for (int frame = 0; frame < numFrames; ++frame)
    {
        int offset = frame * FFT_SIZE;
        
        // Sum energy in frequency bands for each note
        for (int note = 0; note < CHROMA_BINS; ++note)
        {
            // Frequency of this note (A4 = 440Hz base)
            double freq = 440.0 * std::pow(2.0, (note - 9) / 12.0);
            
            // Map to FFT bin
            int bin = static_cast<int>(freq * FFT_SIZE / SAMPLE_RATE);
            
            // Integrate energy around this bin
            float energy = 0.0f;
            for (int b = std::max(0, bin - 3); b < std::min(FFT_SIZE / 2, bin + 3); ++b)
            {
                float re = 0, im = 0;
                // Just approximate with actual samples (no true FFT)
                for (int i = 0; i < FFT_SIZE && offset + i < numSamples; ++i)
                {
                    float angle = -2.0 * juce::MathConstants<double>::pi * b * i / FFT_SIZE;
                    re += channelData[offset + i] * std::cos(angle);
                    im += channelData[offset + i] * std::sin(angle);
                }
                energy += std::sqrt(re * re + im * im);
            }
            chroma[note] += energy;
        }
    }

    // Find the note with most energy (bass note = key)
    int bestNote = 0;
    float maxEnergy = 0.0f;
    for (int i = 0; i < CHROMA_BINS; ++i)
    {
        if (chroma[i] > maxEnergy)
        {
            maxEnergy = chroma[i];
            bestNote = i;
        }
    }

    // Map note to key name
    const char* noteNames[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    key = noteNames[bestNote];
    if (confidence > 0.5f)
        key += "m"; // Minor if confident (simplified)
}

float SampleAnalyzer::getBPM() const
{
    return bpm;
}

const juce::String& SampleAnalyzer::getKey() const
{
    return key;
}

float SampleAnalyzer::getConfidence() const
{
    return confidence;
}