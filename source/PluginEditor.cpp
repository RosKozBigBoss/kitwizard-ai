/*
  ==============================================================================
    PluginEditor.cpp - KitWizardAI
    Loop Library Mixer - distinct from DAW Buddy compressor
  ==============================================================================
*/

#include "PluginEditor.h"
#include "PluginProcessor.h"

KitWizardAIEditor::KitWizardAIEditor(KitWizardAIProcessor& p)
    : juce::AudioProcessorEditor(p)
    , waveformData(300, 0.0f)
    , selectedIndex(-1)
{
    setSize(900, 550);
    setResizable(true, true);
    setResizeLimits(700, 400, 1600, 900);

    // Title
    addAndMakeVisible(titleLabel);
    titleLabel.setText("KIT WIZARD | HiT_sHoP", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(ACCENT_PURPLE));

    // Buttons
    addAndMakeVisible(loadButton);
    loadButton.setButtonText("+ ADD");
    loadButton.setColour(juce::TextButton::buttonColourId, juce::Colour(ACCENT_PURPLE));
    loadButton.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    loadButton.addListener(this);

    addAndMakeVisible(clearButton);
    clearButton.setButtonText("CLEAR");
    clearButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xFF374151));
    clearButton.setColour(juce::TextButton::textColourOnId, juce::Colour(TEXT_DIM));
    clearButton.addListener(this);

    addAndMakeVisible(playButton);
    playButton.setButtonText("▶ PLAY");
    playButton.setColour(juce::TextButton::buttonColourId, juce::Colour(PLAY_GREEN));
    playButton.setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    playButton.addListener(this);
    playButton.setEnabled(false);

    addAndMakeVisible(stopButton);
    stopButton.setButtonText("■ STOP");
    stopButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xFF374151));
    stopButton.setColour(juce::TextButton::textColourOnId, juce::Colour(TEXT_DIM));
    stopButton.addListener(this);
    stopButton.setEnabled(false);

    addAndMakeVisible(nowPlayingLabel);
    nowPlayingLabel.setText("Drop samples or click ADD", juce::dontSendNotification);
    nowPlayingLabel.setFont(juce::Font(12.0f));
    nowPlayingLabel.setColour(juce::Label::textColourId, juce::Colour(TEXT_DIM));

    // Volume
    addAndMakeVisible(masterVolume);
    masterVolume.setRange(0.0, 1.0);
    masterVolume.setValue(1.0);
    masterVolume.setTextBoxStyle(juce::Slider::TextBoxBelow, true, 50, 20);
    masterVolume.setColour(juce::Slider::thumbColourId, juce::Colour(ACCENT_CYAN));

    addAndMakeVisible(layerVolume);
    layerVolume.setRange(0.0, 1.0);
    layerVolume.setValue(0.8);
    layerVolume.setTextBoxStyle(juce::Slider::TextBoxBelow, true, 50, 20);
    layerVolume.setColour(juce::Slider::thumbColourId, juce::Colour(ACCENT_PURPLE));

    // Info
    addAndMakeVisible(bpmLabel);
    bpmLabel.setText("-- BPM", juce::dontSendNotification);
    bpmLabel.setFont(juce::Font(13.0f, juce::Font::bold));
    bpmLabel.setColour(juce::Label::textColourId, juce::Colour(ACCENT_CYAN));

    addAndMakeVisible(keyLabel);
    keyLabel.setText("KEY: --", juce::dontSendNotification);
    keyLabel.setFont(juce::Font(13.0f, juce::Font::bold));
    keyLabel.setColour(juce::Label::textColourId, juce::Colour(ACCENT_PURPLE));

    addAndMakeVisible(durationLabel);
    durationLabel.setText("DUR: --", juce::dontSendNotification);
    durationLabel.setFont(juce::Font(12.0f));
    durationLabel.setColour(juce::Label::textColourId, juce::Colour(TEXT_DIM));

    addAndMakeVisible(sampleCountLabel);
    sampleCountLabel.setText("0 samples", juce::dontSendNotification);
    sampleCountLabel.setFont(juce::Font(10.0f));
    sampleCountLabel.setColour(juce::Label::textColourId, juce::Colour(TEXT_DIM));

    addAndMakeVisible(waveformArea);

    startTimer(60);
}

KitWizardAIEditor::~KitWizardAIEditor()
{
    stopTimer();
}

void KitWizardAIEditor::paint(juce::Graphics& g)
{
    // Background gradient
    juce::ColourGradient gradient(
        juce::Colour(BG_TOP),
        0.0f, 0.0f,
        juce::Colour(BG_BOTTOM),
        0.0f, (float)getHeight(),
        false);
    g.setGradientFill(gradient);
    g.fillAll();

    int w = getWidth();
    int h = getHeight();

    // Sidebar background
    g.setColour(juce::Colour(SIDEBAR_BG));
    g.fillRect(0, 0, SIDEBAR_W, h);

    // Sidebar border
    g.setColour(juce::Colour(0xFF30363d));
    g.drawLine((float)SIDEBAR_W, 0.0f, (float)SIDEBAR_W, (float)h, 1.0f);

    // Main waveform area background
    g.setColour(juce::Colour(0xFF0d1117));
    g.fillRect(SIDEBAR_W + 1, 50, w - SIDEBAR_W - 1, h - 100);

    // Waveform border
    g.setColour(juce::Colour(0xFF21262d));
    g.drawRoundedRectangle((float)SIDEBAR_W + 10.0f, 55.0f, (float)w - SIDEBAR_W - 20.0f,
                            (float)h - 115.0f, 8.0f, 1.0f);

    // Draw waveform
    if (!waveformData.empty())
    {
        auto bounds = waveformArea.getBounds();
        float midY = (float)bounds.getY() + (float)bounds.getHeight() * 0.5f;
        float height = (float)bounds.getHeight() * 0.42f;

        // Glow
        g.setColour(juce::Colour(ACCENT_CYAN).withAlpha(0.25f));
        for (size_t i = 0; i < waveformData.size() - 1; ++i)
        {
            float x1 = (float)bounds.getX() + (float)i / waveformData.size() * (float)bounds.getWidth();
            float x2 = (float)bounds.getX() + (float)(i + 1) / waveformData.size() * (float)bounds.getWidth();
            float y1 = midY - waveformData[i] * height * 1.3f;
            float y2 = midY - waveformData[i + 1] * height * 1.3f;
            g.drawLine(x1, y1, x2, y2, 3.5f);
        }

        // Main line
        g.setColour(juce::Colour(ACCENT_CYAN));
        for (size_t i = 0; i < waveformData.size() - 1; ++i)
        {
            float x1 = (float)bounds.getX() + (float)i / waveformData.size() * (float)bounds.getWidth();
            float x2 = (float)bounds.getX() + (float)(i + 1) / waveformData.size() * (float)bounds.getWidth();
            float y1 = midY - waveformData[i] * height;
            float y2 = midY - waveformData[i + 1] * height;
            g.drawLine(x1, y1, x2, y2, 1.5f);
        }

        // Center line
        g.setColour(juce::Colour(ACCENT_CYAN).withAlpha(0.3f));
        g.drawLine((float)bounds.getX(), midY, (float)bounds.getRight(), midY, 1.0f);
    }

    // Sample list items
    int listTop = 45;
    int listBottom = h - 45;
    int itemY = listTop;
    int visibleItems = (listBottom - listTop) / ITEM_HEIGHT;

    for (int i = 0; i < (int)sampleFiles.size() && i < visibleItems + 2; ++i)
    {
        bool isSelected = (i == selectedIndex);
        bool isHover = false;

        if (isSelected)
        {
            g.setColour(juce::Colour(ACCENT_PURPLE).withAlpha(0.3f));
            g.fillRect(2, itemY, SIDEBAR_W - 4, ITEM_HEIGHT - 1);
        }

        // Item background
        g.setColour(isSelected ? juce::Colour(ITEM_HOVER) : juce::Colour(ITEM_BG));
        g.fillRect(2, itemY + 1, SIDEBAR_W - 4, ITEM_HEIGHT - 2);

        // Playing indicator
        if (isSelected)
        {
            g.setColour(juce::Colour(PLAY_GREEN));
            g.fillRect(2, itemY + 1, 3, ITEM_HEIGHT - 2);
        }

        // Sample name
        g.setColour(isSelected ? juce::Colour(TEXT_BRIGHT) : juce::Colour(TEXT_DIM));
        g.setFont(juce::Font(11.0f));

        juce::String name = sampleNames[i];
        if (name.length() > 22)
            name = name.substring(0, 22) + "...";

        g.drawText(name, 10, itemY + 1, SIDEBAR_W - 20, ITEM_HEIGHT - 1,
                   juce::Justification::left);

        itemY += ITEM_HEIGHT;
    }

    // Bottom bar
    g.setColour(juce::Colour(0xFF161b22));
    g.fillRect(0, h - 42, w, 42);
    g.setColour(juce::Colour(0xFF30363d));
    g.drawLine(0.0f, (float)(h - 42), (float)w, (float)(h - 42), 1.0f);

    // Labels
    g.setColour(juce::Colour(TEXT_DIM));
    g.setFont(juce::Font(9.0f));
    g.drawText("MASTER", 10, h - 35, 50, 15, juce::Justification::left);
    g.drawText("LAYER", w - 120, h - 35, 50, 15, juce::Justification::left);
}

void KitWizardAIEditor::resized()
{
    int w = getWidth();
    int h = getHeight();

    // Header
    titleLabel.setBounds(10, 8, 120, 28);
    loadButton.setBounds(SIDEBAR_W - 110, 8, 50, 24);
    clearButton.setBounds(SIDEBAR_W - 55, 8, 48, 24);

    // Sidebar list
    int listTop = 40;
    sampleCountLabel.setBounds(10, listTop, SIDEBAR_W - 20, 18);
    // Click handling done in paint

    // Main area info
    bpmLabel.setBounds(SIDEBAR_W + 20, 10, 90, 25);
    keyLabel.setBounds(SIDEBAR_W + 120, 10, 90, 25);
    durationLabel.setBounds(SIDEBAR_W + 220, 10, 100, 25);

    // Waveform
    waveformArea.setBounds(SIDEBAR_W + 15, 40, w - SIDEBAR_W - 30, h - 100);

    // Controls
    playButton.setBounds(SIDEBAR_W + 20, h - 38, 70, 28);
    stopButton.setBounds(SIDEBAR_W + 95, h - 38, 60, 28);
    nowPlayingLabel.setBounds(SIDEBAR_W + 160, h - 34, w - SIDEBAR_W - 300, 20);

    // Volume
    masterVolume.setBounds(10, h - 38, 70, 30);
    layerVolume.setBounds(w - 110, h - 38, 80, 30);
}

void KitWizardAIEditor::timerCallback()
{
    auto& p = dynamic_cast<KitWizardAIProcessor&>(processor);
    auto& analyzer = p.sampleAnalyzer;
    auto& player = p.audioFilePlayer;

    float bpm = analyzer.getBPM();
    bpmLabel.setText(juce::String(bpm, 0) + " BPM", juce::dontSendNotification);
    keyLabel.setText("KEY: " + analyzer.getKey(), juce::dontSendNotification);

    if (player.isLoaded())
    {
        durationLabel.setText("DUR: " + juce::String(player.getDuration(), 1) + "s", juce::dontSendNotification);
        waveformData = player.getWaveformData();
    }

    sampleCountLabel.setText(juce::String(sampleFiles.size()) + " samples", juce::dontSendNotification);
    repaint();
}

void KitWizardAIEditor::buttonClicked(juce::Button* button)
{
    if (button == &loadButton)
    {
        loadSampleFile();
    }
    else if (button == &clearButton)
    {
        sampleFiles.clear();
        sampleNames.clear();
        selectedIndex = -1;
        waveformData.clear();
        waveformData.resize(300, 0.0f);
        playButton.setEnabled(false);
        stopButton.setEnabled(false);
        nowPlayingLabel.setText("Drop samples or click ADD", juce::dontSendNotification);
        repaint();
    }
    else if (button == &playButton)
    {
        if (selectedIndex >= 0)
            playSample(selectedIndex);
    }
    else if (button == &stopButton)
    {
        stopAll();
    }
}

void KitWizardAIEditor::loadSampleFile()
{
    fileChooser = std::make_unique<juce::FileChooser>("Add Samples",
        juce::File::getSpecialLocation(juce::File::userMusicDirectory),
        "*.wav;*.aif;*.aiff;*.mp3;*.flac;*.ogg");

    fileChooser->launchAsync(juce::FileBrowserComponent::openMode,
        [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file.exists())
            {
                addSampleToLibrary(file);
            }
        });
}

void KitWizardAIEditor::addSampleToLibrary(const juce::File& file)
{
    auto& p = dynamic_cast<KitWizardAIProcessor&>(processor);
    p.loadSampleFile(file);

    sampleFiles.push_back(file);
    sampleNames.push_back(file.getFileName());
    selectedIndex = (int)sampleFiles.size() - 1;

    auto& player = p.audioFilePlayer;
    auto& analyzer = p.sampleAnalyzer;

    durationLabel.setText("DUR: " + juce::String(player.getDuration(), 1) + "s", juce::dontSendNotification);
    bpmLabel.setText(juce::String(analyzer.getBPM(), 0) + " BPM", juce::dontSendNotification);
    keyLabel.setText("KEY: " + analyzer.getKey(), juce::dontSendNotification);
    waveformData = player.getWaveformData();

    playButton.setEnabled(true);
    stopButton.setEnabled(true);
    nowPlayingLabel.setText(file.getFileName(), juce::dontSendNotification);
    repaint();
}

void KitWizardAIEditor::playSample(int index)
{
    if (index < 0 || index >= (int)sampleFiles.size())
        return;

    auto& p = dynamic_cast<KitWizardAIProcessor&>(processor);
    p.loadSampleFile(sampleFiles[index]);

    nowPlayingLabel.setText(sampleNames[index], juce::dontSendNotification);
    repaint();
}

void KitWizardAIEditor::stopAll()
{
    auto& p = dynamic_cast<KitWizardAIProcessor&>(processor);
    p.audioFilePlayer.releaseResources();
    nowPlayingLabel.setText("Stopped", juce::dontSendNotification);
    repaint();
}

void KitWizardAIEditor::handleSampleClick(int x, int y)
{
    int listTop = 40;
    int relY = y - listTop;

    if (relY >= 0 && sampleFiles.size() > 0)
    {
        int clickedIndex = relY / ITEM_HEIGHT;
        if (clickedIndex >= 0 && clickedIndex < (int)sampleFiles.size())
        {
            selectedIndex = clickedIndex;
            playSample(clickedIndex);
        }
    }
}

void KitWizardAIEditor::filesDropped(const juce::StringArray& files, int, int)
{
    for (const auto& path : files)
    {
        juce::File file(path);
        if (file.existsAsFile())
        {
            addSampleToLibrary(file);
        }
    }
}

void KitWizardAIEditor::mouseDown(const juce::MouseEvent& event)
{
    int x = event.getPosition().getX();
    int y = event.getPosition().getY();

    if (x >= 0 && x < SIDEBAR_W && y >= 40 && y < getHeight() - 45)
    {
        handleSampleClick(x, y);
    }
}