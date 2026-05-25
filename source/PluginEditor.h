/*
  ==============================================================================
    PluginEditor.h - KitWizardAI
    Loop Library Mixer - distinct from compressor-style DAW Buddy
  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "AudioFilePlayer.h"
#include "SampleAnalyzer.h"

class KitWizardAIProcessor;

class KitWizardAIEditor : public juce::AudioProcessorEditor,
                          public juce::Timer,
                          public juce::FileDragAndDropTarget,
                          private juce::Button::Listener
{
public:
    explicit KitWizardAIEditor(KitWizardAIProcessor&);
    ~KitWizardAIEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void buttonClicked(juce::Button* button) override;
    void loadSampleFile();
    void addSampleToLibrary(const juce::File& file);
    void playSample(int index);
    void stopAll();

    std::unique_ptr<juce::FileChooser> fileChooser;

    juce::Label titleLabel;
    juce::TextButton loadButton;
    juce::TextButton clearButton;
    juce::TextButton playButton;
    juce::TextButton stopButton;
    juce::Label nowPlayingLabel;

    std::vector<juce::File> sampleFiles;
    std::vector<juce::String> sampleNames;
    int selectedIndex = -1;

    juce::Component waveformArea;
    std::vector<float> waveformData;

    juce::Slider masterVolume;
    juce::Slider layerVolume;

    juce::Label bpmLabel;
    juce::Label keyLabel;
    juce::Label durationLabel;
    juce::Label sampleCountLabel;

    void timerCallback() override;
    void filesDropped(const juce::StringArray& files, int, int) override;
    bool isInterestedInFileDrag(const juce::StringArray&) override { return true; }
    void mouseDown(const juce::MouseEvent& event) override;

    void handleSampleClick(int x, int y);

    static constexpr int ITEM_HEIGHT = 28;
    static constexpr int SIDEBAR_W = 200;

    // Color scheme - GitHub dark style, distinct from compressor
    static constexpr int BG_TOP = 0xFF0d1117;
    static constexpr int BG_BOTTOM = 0xFF161b22;
    static constexpr int SIDEBAR_BG = 0xFF21262d;
    static constexpr int ITEM_BG = 0xFF30363d;
    static constexpr int ITEM_HOVER = 0xFF3d444d;
    static constexpr int ACCENT_PURPLE = 0xFF7c3aed;
    static constexpr int ACCENT_CYAN = 0xFF06b6d4;
    static constexpr int TEXT_DIM = 0xFF8b949e;
    static constexpr int TEXT_BRIGHT = 0xFFf0f6fc;
    static constexpr int PLAY_GREEN = 0xFF10b981;
    static constexpr int ACCENT_GOLD = 0xFFf59e0b;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(KitWizardAIEditor)
};