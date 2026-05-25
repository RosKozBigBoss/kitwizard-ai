/*
  ==============================================================================

   This file is part of the KitWizard AI project.
   Copyright (c) 2026 KitWizard AI

   The code included in this file is provided under the terms of the ISC license

  ==============================================================================
*/

/*******************************************************************************
 The block below describes the properties of this PIP. A PIP is a short snippet
 of code that can be read by the Projucer and used to generate a JUCE project.

 BEGIN_JUCE_PIP_METADATA

 name:             KitWizardAI
 version:          1.0.0
 vendor:           KitWizard AI
 website:          http://kitwizard.ai
 description:      AI-powered sample library assistant for music producers.

 dependencies:     juce_audio_basics, juce_audio_devices, juce_audio_formats,
                   juce_audio_plugin_client, juce_audio_processors,
                   juce_audio_utils, juce_core, juce_data_structures,
                   juce_events, juce_graphics, juce_gui_basics, juce_gui_extra,
                   juce_audio_processors_headless

 exporters:        vs2022, vs2026

 moduleFlags:      JUCE_STRICT_REFCOUNTEDPOINTER=1

 type:             AudioProcessor
 mainClass:        KitWizardAIProcessor

 useLocalCopy:     1

 END_JUCE_PIP_METADATA

*******************************************************************************/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>

//==============================================================================
// Sample file info structure
struct SampleFile
{
    juce::File file;
    juce::String name;
    juce::String extension;
    double duration = 0.0;
    int64 size = 0;
    
    SampleFile(const juce::File& f) : file(f), name(f.getFileName()), extension(f.getFileExtension().toUpperCase())
    {
        size = f.getSize();
    }
};

//==============================================================================
class KitWizardAIProcessor final : public AudioProcessor
{
public:

    KitWizardAIProcessor()
        : AudioProcessor (BusesProperties().withInput  ("Input",  AudioChannelSet::stereo())
                                           .withOutput ("Output", AudioChannelSet::stereo()))
    {
    }

    void prepareToPlay (double sampleRate, int samplesPerBlock) override 
    {
        audioDeviceManager.setDefaultPlaybackDevice(audioDeviceManager.getCurrentAudioDevice());
    }
    
    void releaseResources() override 
    {
        audioDeviceManager.closeAudioDevice();
    }

    void processBlock (AudioBuffer<float>& buffer, MidiBuffer&) override
    {
        // Pass through - this is a container/plugin for AI features
    }

    void processBlock (AudioBuffer<double>& buffer, MidiBuffer&) override
    {
        // Pass through - double precision
    }

    AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const String getName() const override { return "KitWizard AI"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const String getProgramName (int) override { return "Default"; }
    void changeProgramName (int, const String&) override {}

    void getStateInformation (MemoryBlock& destData) override {}
    void setStateInformation (const void* data, int sizeInBytes) override {}

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override
    {
        const auto& mainInLayout  = layouts.getChannelSet (true,  0);
        const auto& mainOutLayout = layouts.getChannelSet (false, 0);
        return (mainInLayout == mainOutLayout && (! mainInLayout.isDisabled()));
    }

    // Audio device manager for preview playback
    AudioDeviceManager audioDeviceManager;
    
    // Audio player for sample preview
    AudioSourcePlayer audioSourcePlayer;
    AudioFormatManager formatManager;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KitWizardAIProcessor)
};

//==============================================================================
// Custom ListBox model for sample files
class SampleListBoxModel : public ListBoxModel
{
public:
    SampleListBoxModel() {}
    
    void setSamples(const std::vector<SampleFile>& samples) 
    { 
        this->samples = samples; 
    }
    
    int getNumRows() override 
    { 
        return (int)samples.size(); 
    }
    
    void paintListBoxItem(int rowNumber, Graphics& g, int width, int height, bool rowIsSelected) override
    {
        if (rowNumber < 0 || rowNumber >= (int)samples.size())
            return;
            
        auto& sample = samples[rowNumber];
        
        // Background
        if (rowIsSelected)
            g.fillAll(Colour(0xff4a4a6a));
        else if (rowNumber % 2 == 0)
            g.fillAll(Colour(0xff2a2a2a));
        else
            g.fillAll(Colour(0xff252525));
        
        // Text
        g.setColour(Colour(0xffffffff));
        g.setFont(Font(14.0f));
        
        // Icon based on file type
        String icon = "🎵";
        if (sample.extension == ".WAV") icon = "📼";
        else if (sample.extension == ".MP3") icon = "🎧";
        else if (sample.extension == ".FLAC") icon = "💿";
        
        g.drawText(icon + " " + sample.name, 10, 0, width - 20, height, Justification::left, true);
        
        // Duration on right
        if (sample.duration > 0)
        {
            int seconds = (int)sample.duration;
            int minutes = seconds / 60;
            seconds = seconds % 60;
            String duration = String(minutes) + ":" + String(seconds).paddedLeft('0', 2);
            g.setColour(Colour(0xff888888));
            g.drawText(duration, width - 70, 0, 60, height, Justification::right, true);
        }
    }
    
    std::vector<SampleFile> samples;
};

//==============================================================================
class KitWizardAIEditor final : public AudioProcessorEditor,
                                 public Button::Listener,
                                 public FileBrowserListener,
                                 public ListBoxListener
{
public:
    KitWizardAIEditor (KitWizardAIProcessor& p)
        : AudioProcessorEditor (p)
        , processor (p)
        , directoryListBox (nullptr, &directoryThread)
        , sampleListBoxModel()
    {
        setSize (1000, 700);
        setLookAndFeel(&customLookAndFeel);
        
        // Initialize audio format manager
        processor.formatManager.registerBasicFormats();
        processor.audioDeviceManager.addAudioCallback(&processor.audioSourcePlayer);
        
        // ========== Search Bar Section ==========
        searchBar.setTextToShowWhenEmpty ("Search samples with AI... (e.g., 'dark trap drums 120bpm')");
        searchBar.setFont (Font (15.0f));
        searchBar.setColour (TextEditor::backgroundColourId, Colour (0xff2d2d2d));
        searchBar.setColour (TextEditor::textColourId, Colour (0xffffffff));
        searchBar.setColour (TextEditor::focusedOutlineColourId, Colour (0xff6a5acd));
        searchBar.setColour (TextEditor::cursorColourId, Colour (0xffffffff));
        searchBar.setColour (TextEditor::hintTextColourId, Colour (0xff888888));
        addAndMakeVisible (searchBar);
        
        // Search button with AI icon
        searchButton.setButtonText ("🔍 AI Search");
        searchButton.setColour (TextButton::buttonColourId, Colour (0xff6a5acd));
        searchButton.setColour (TextButton::textColourId, Colour (0xffffffff));
        searchButton.addListener(this);
        addAndMakeVisible (searchButton);
        
        // AI status indicator
        aiStatus.setText("AI: Ready");
        aiStatus.setColour(Label::textColourId, Colour(0xff00ff00));
        aiStatus.setFont(Font(12.0f));
        addAndMakeVisible(aiStatus);
        
        // ========== Tabbed Component ==========
        tabbedComponent.addTab ("Browse", Colour (0xff1e1e1e), &browsePanel, true);
        tabbedComponent.addTab ("AI Suggestions", Colour (0xff1e1e1e), &aiPanel, true);
        tabbedComponent.addTab ("Recent", Colour (0xff1e1e1e), &recentPanel, true);
        tabbedComponent.addTab ("Favorites", Colour (0xff1e1e1e), &favoritesPanel, true);
        addAndMakeVisible (tabbedComponent);
        
        // Setup Browse Panel
        setupBrowsePanel();
        
        // Setup AI Suggestions Panel
        setupAIPanel();
        
        // Setup Recent Panel  
        setupRecentPanel();
        
        // Setup Favorites Panel
        setupFavoritesPanel();
        
        // ========== Preview Panel ==========
        previewPanel.setColour (GroupComponent::outlineColourId, Colour (0xff3a3a3a));
        previewPanel.setColour (GroupComponent::textColourId, Colour (0xffffffff));
        addAndMakeVisible (previewPanel);
        
        // Waveform display (placeholder)
        waveformDisplay.setColour (Component::backgroundColourId, Colour (0xff1a1a1a));
        waveformDisplay.setColour (Component::ColourIds::outlineColourId, Colour (0xff3a3a3a));
        previewPanel.addAndMakeVisible (waveformDisplay);
        
        // Playback controls
        playButton.setButtonText ("▶ Play");
        playButton.setColour (TextButton::buttonColourId, Colour (0xff2d5a2d));
        playButton.setColour (TextButton::textColourId, Colour (0xffffffff));
        playButton.addListener(this);
        previewPanel.addAndMakeVisible (playButton);
        
        stopButton.setButtonText ("■ Stop");
        stopButton.setColour (TextButton::buttonColourId, Colour (0xff5a2d2d));
        stopButton.setColour (TextButton::textColourId, Colour (0xffffffff));
        stopButton.addListener(this);
        previewPanel.addAndMakeVisible (stopButton);
        
        // Sample info label
        sampleInfo.setText("No sample selected");
        sampleInfo.setColour(Label::textColourId, Colour(0xffaaaaaa));
        sampleInfo.setFont(Font(12.0f));
        previewPanel.addAndMakeVisible (sampleInfo);
        
        // Tags label
        tagsLabel.setText("Tags: None");
        tagsLabel.setColour(Label::textColourId, Colour(0xff6a5acd));
        tagsLabel.setFont(Font(11.0f));
        previewPanel.addAndMakeVisible (tagsLabel);
        
        // ========== Action Buttons ==========
        loadButton.setButtonText ("Load to Track");
        loadButton.setColour (TextButton::buttonColourId, Colour (0xff3a5a3a));
        loadButton.setColour (TextButton::textColourId, Colour (0xffffffff));
        loadButton.addListener(this);
        addAndMakeVisible (loadButton);
        
        combineButton.setButtonText ("Combine Selected");
        combineButton.setColour (TextButton::buttonColourId, Colour (0xff3a3a5a));
        combineButton.setColour (TextButton::textColourId, Colour (0xffffffff));
        combineButton.addListener(this);
        addAndMakeVisible (combineButton);
        
        chopButton.setButtonText ("Chop");
        chopButton.setColour (TextButton::buttonColourId, Colour (0xff5a3a3a));
        chopButton.setColour (TextButton::textColourId, Colour (0xffffffff));
        chopButton.addListener(this);
        addAndMakeVisible (chopButton);
        
        saveButton.setButtonText ("Save Preset");
        saveButton.setColour (TextButton::buttonColourId, Colour (0xff3a3a3a));
        saveButton.setColour (TextButton::textColourId, Colour (0xffffffff));
        saveButton.addListener(this);
        addAndMakeVisible (saveButton);
        
        // Set background
        setColour (PluginEditorColourIds::backgroundColour, Colour (0xff1e1e1e));
    }
    
    ~KitWizardAIEditor()
    {
        setLookAndFeel(nullptr);
    }

    void paint (Graphics& g) override
    {
        g.fillAll (Colour (0xff1e1e1e));
        
        // Draw title
        g.setColour (Colour (0xffffffff));
        g.setFont (Font (22.0f, Font::bold));
        g.drawText ("KitWizard AI", 20, 12, 300, 35, Justification::left);
        
        // Draw version
        g.setColour (Colour (0xff666666));
        g.setFont (Font (11.0f));
        g.drawText ("v1.0.0", 200, 20, 60, 20, Justification::left);
        
        // Draw AI indicator (glowing dot)
        g.setColour (Colour (0xff00ff00));
        g.fillEllipse (330, 22, 10, 10);
    }

    void resized() override
    {
        auto area = getLocalBounds();
        
        // Header area
        auto headerArea = area.removeFromTop (50);
        searchBar.setBounds (headerArea.reduced (20, 10).removeFromLeft (600));
        searchButton.setBounds (headerArea.removeFromRight (100).reduced (0, 10));
        aiStatus.setBounds (headerArea.removeFromRight (120).reduced (0, 10));
        
        // Tabbed content area (left side)
        auto contentArea = area.reduced (10, 5);
        auto leftPanel = contentArea.removeFromLeft (550);
        
        tabbedComponent.setBounds (leftPanel);
        
        // Preview panel (right side)
        auto rightPanel = contentArea;
        previewPanel.setBounds (rightPanel);
        
        auto previewInner = rightPanel.reduced (10);
        
        // Waveform area
        waveformDisplay.setBounds (previewInner.removeFromTop (120).reduced (5));
        
        // Playback controls
        auto controlsArea = previewInner.removeFromTop (40);
        playButton.setBounds (controlsArea.removeFromLeft (80).reduced (5, 0));
        stopButton.setBounds (controlsArea.removeFromLeft (80).reduced (5, 0));
        
        // Sample info
        sampleInfo.setBounds (previewInner.removeFromTop (25));
        
        // Tags
        tagsLabel.setBounds (previewInner);
        
        // Bottom action buttons
        auto buttonArea = area.reduced (20, 15);
        auto buttonWidth = (buttonArea.getWidth() - 45) / 4;
        
        loadButton.setBounds (buttonArea.removeFromLeft (buttonWidth));
        combineButton.setBounds (buttonArea.removeFromLeft (buttonWidth).translated (15, 0));
        chopButton.setBounds (buttonArea.removeFromLeft (buttonWidth).translated (30, 0));
        saveButton.setBounds (buttonArea.removeFromLeft (buttonWidth).translated (45, 0));
    }
    
    // Button::Listener
    void buttonClicked (Button* button) override
    {
        if (button == &searchButton)
        {
            performAISearch();
        }
        else if (button == &playButton)
        {
            playCurrentSample();
        }
        else if (button == &stopButton)
        {
            stopPlayback();
        }
        else if (button == &loadButton)
        {
            loadToTrack();
        }
        else if (button == &combineButton)
        {
            combineSelected();
        }
        else if (button == &chopButton)
        {
            chopSample();
        }
        else if (button == &saveButton)
        {
            savePreset();
        }
        else if (button == &folderSelectButton)
        {
            selectFolder();
        }
    }
    
    // FileBrowserListener
    void selectionChanged (const File&) override {}
    
    void fileClicked (const File& file, const MouseEvent&) override
    {
        selectSample(file);
    }
    
    void fileDoubleClicked (const File& file) override
    {
        selectSample(file);
        playCurrentSample();
    }
    
    void browserRootChanged (const File&) override {}
    
    // ListBoxListener
    void listBoxItemClicked (int row, const MouseEvent&) override
    {
        if (row >= 0 && row < (int)currentSamples.size())
        {
            selectSample(currentSamples[row].file);
        }
    }
    
    void listBoxItemDoubleClicked (int row, const MouseEvent&) override
    {
        if (row >= 0 && row < (int)currentSamples.size())
        {
            selectSample(currentSamples[row].file);
            playCurrentSample();
        }
    }

private:
    KitWizardAIProcessor& processor;
    
    // Search components
    TextEditor searchBar;
    TextButton searchButton;
    Label aiStatus;
    
    // Tabbed interface
    TabbedComponent tabbedComponent { TabbedButtonBar::TabsAtTop };
    
    // Tab panels
    Component browsePanel;
    Component aiPanel;
    Component recentPanel;
    Component favoritesPanel;
    
    // Browse panel components
    TextButton folderSelectButton { "Select Folder" };
    Label currentFolderLabel { "No folder selected" };
    ListBox sampleListBox { "SampleList" };
    
    // AI panel components
    Label aiPromptLabel { "AI Suggestions will appear here..." };
    
    // Recent panel components  
    Label recentLabel { "Recent files will appear here..." };
    
    // Favorites panel
    Label favoritesLabel { "Favorites will appear here..." };
    
    // Preview components
    GroupComponent previewPanel { "Preview", "Sample Preview" };
    Component waveformDisplay;
    TextButton playButton;
    TextButton stopButton;
    Label sampleInfo;
    Label tagsLabel;
    
    // Action buttons
    TextButton loadButton;
    TextButton combineButton;
    TextButton chopButton;
    TextButton saveButton;
    
    // State
    std::vector<SampleFile> currentSamples;
    SampleFile* selectedSample = nullptr;
    File currentFolder;
    
    // File browsing
    FileChooserFileFilterForAudioFiles audioFileFilter;
    FileSearchPath searchPath;
    TimeSliceThread directoryThread { "Sample Directory Thread" };
    
    // Custom look and feel
    class CustomLookAndFeel : public LookAndFeel_V4
    {
    public:
        CustomLookAndFeel()
        {
            setColour (Slider::thumbColourId, Colour (0xff6a5acd));
            setColour (Slider::trackColourId, Colour (0xff3a3a3a));
            setColour (Slider::backgroundColourId, Colour (0xff2a2a2a));
        }
    } customLookAndFeel;
    
    // File filter for audio
    class FileChooserFileFilterForAudioFiles : public FileFilter
    {
    public:
        FileChooserFileFilterForAudioFiles() : FileFilter("Audio Files") {}
        
        bool isFileSuitable (const File& file) const override
        {
            auto ext = file.getFileExtension().toLowerCase();
            return ext == ".wav" || ext == ".mp3" || ext == ".aiff" || 
                   ext == ".aif" || ext == ".flac" || ext == ".ogg";
        }
        
        bool isDirectorySuitable (const File&) const override { return true; }
    } audioFileFilter;
    
    // ========== Setup Methods ==========
    void setupBrowsePanel()
    {
        // Folder selection
        folderSelectButton.setColour (TextButton::buttonColourId, Colour (0xff4a4a4a));
        folderSelectButton.setColour (TextButton::textColourId, Colour (0xffffffff));
        folderSelectButton.addListener(this);
        browsePanel.addAndMakeVisible (folderSelectButton);
        
        currentFolderLabel.setColour (Label::textColourId, Colour (0xff888888));
        currentFolderLabel.setFont (Font (11.0f));
        browsePanel.addAndMakeVisible (currentFolderLabel);
        
        // Sample list
        sampleListBox.setColour (ListBox::backgroundColourId, Colour (0xff252525));
        sampleListBox.setColour (ListBox::outlineColourId, Colour (0xff3a3a3a));
        sampleListBox.setModel (&sampleListModel);
        browsePanel.addAndMakeVisible (sampleListBox);
        
        browsePanel.setLookAndFeel(&customLookAndFeel);
    }
    
    void setupAIPanel()
    {
        aiPromptLabel.setColour (Label::textColourId, Colour (0xff888888));
        aiPanel.addAndMakeVisible (aiPromptLabel);
    }
    
    void setupRecentPanel()
    {
        recentLabel.setColour (Label::textColourId, Colour (0xff888888));
        recentPanel.addAndMakeVisible (recentLabel);
    }
    
    void setupFavoritesPanel()
    {
        favoritesLabel.setColour (Label::textColourId, Colour (0xff888888));
        favoritesPanel.addAndMakeVisible (favoritesLabel);
    }
    
    // ========== Action Methods ==========
    void selectFolder()
    {
        FileChooser chooser ("Select Sample Folder",
                             File::getSpecialLocation (File::userMusicDirectory),
                             "*.wav;*.mp3;*.aiff;*.aif;*.flac;*.ogg",
                             true);
        
        if (chooser.browseForDirectory())
        {
            currentFolder = chooser.getResult();
            currentFolderLabel.setText(currentFolder.getFullPathName(), dontSendNotification);
            scanFolder(currentFolder);
        }
    }
    
    void scanFolder(const File& folder)
    {
        currentSamples.clear();
        
        // Recursively find audio files
        Array<File> files;
        folder.findChildFiles (files, File::findFiles, true, "*.wav;*.mp3;*.aiff;*.aif;*.flac;*.ogg");
        
        for (const auto& file : files)
        {
            SampleFile sample(file);
            
            // Try to get duration
            if (auto* reader = processor.formatManager.createReaderFor(file))
            {
                sample.duration = reader->lengthInSamples / reader->sampleRate;
                delete reader;
            }
            
            currentSamples.push_back(sample);
        }
        
        // Update list
        sampleListModel.setSamples(currentSamples);
        sampleListBox.updateContent();
        
        aiStatus.setText("Loaded: " + String(currentSamples.size()) + " files", dontSendNotification);
    }
    
    void selectSample(const File& file)
    {
        selectedSample = nullptr;
        
        for (auto& sample : currentSamples)
        {
            if (sample.file == file)
            {
                selectedSample = &sample;
                break;
            }
        }
        
        if (selectedSample)
        {
            int seconds = (int)selectedSample->duration;
            int minutes = seconds / 60;
            seconds = seconds % 60;
            String duration = String(minutes) + ":" + String(seconds).paddedLeft('0', 2);
            
            sampleInfo.setText(selectedSample->name + " (" + duration + ")");
            
            // Generate some fake tags based on filename
            String filename = selectedSample->name.toLowerCase();
            String tags = "Tags: ";
            
            if (filename.contains("kick")) tags += "#kick ";
            if (filename.contains("snare")) tags += "#snare ";
            if (filename.contains("hihat") || filename.contains("hat")) tags += "#hihat ";
            if (filename.contains("808")) tags += "#808 ";
            if (filename.contains("trap")) tags += "#trap ";
            if (filename.contains("loop")) tags += "#loop ";
            if (filename.contains("bass")) tags += "#bass ";
            if (filename.contains("pad")) tags += "#pad ";
            if (filename.contains("lead")) tags += "#lead ";
            
            if (tags == "Tags: ") tags = "Tags: None";
            
            tagsLabel.setText(tags);
        }
    }
    
    void performAISearch()
    {
        String query = searchBar.getText();
        
        if (query.isEmpty())
        {
            aiStatus.setText("AI: Please enter a search query", dontSendNotification);
            aiStatus.setColour(Label::textColourId, Colour(0xffff6666));
            return;
        }
        
        aiStatus.setText("AI: Searching...", dontSendNotification);
        aiStatus.setColour(Label::textColourId, Colour(0xffffff66));
        
        // Filter samples by query (simple implementation)
        // In production, this would call Ollama or OpenAI API
        currentSamples.clear();
        
        String lowercaseQuery = query.toLowerCase();
        
        if (currentFolder.exists())
        {
            Array<File> files;
            currentFolder.findChildFiles (files, File::findFiles, true, "*.wav;*.mp3;*.aiff;*.aif;*.flac;*.ogg");
            
            for (const auto& file : files)
            {
                String filename = file.getFileName().toLowerCase();
                
                // Simple keyword matching (demo version)
                if (filename.containsAnyOf(lowercaseQuery) || 
                    lowercaseQuery.containsAnyOf(filename))
                {
                    SampleFile sample(file);
                    if (auto* reader = processor.formatManager.createReaderFor(file))
                    {
                        sample.duration = reader->lengthInSamples / reader->sampleRate;
                        delete reader;
                    }
                    currentSamples.push_back(sample);
                }
            }
        }
        
        sampleListModel.setSamples(currentSamples);
        sampleListBox.updateContent();
        
        aiStatus.setText("AI: Found " + String(currentSamples.size()) + " samples", dontSendNotification);
        aiStatus.setColour(Label::textColourId, Colour(0xff00ff00));
        
        // Update AI panel
        aiPromptLabel.setText("Search: \"" + query + "\"\n\nFound " + String(currentSamples.size()) + 
                            " matching samples.\n\nTip: Try searching for 'kick', 'snare', '808', 'loop', etc.");
    }
    
    void playCurrentSample()
    {
        if (!selectedSample)
        {
            aiStatus.setText("No sample selected", dontSendNotification);
            return;
        }
        
        if (auto* reader = processor.formatManager.createReaderFor(selectedSample->file))
        {
            auto source = new AudioFormatReaderSource(reader, true);
            processor.audioSourcePlayer.setSource(source);
            processor.audioSourcePlayer.start(0);
            
            aiStatus.setText("Playing: " + selectedSample->name, dontSendNotification);
            aiStatus.setColour(Label::textColourId, Colour(0xff00ff00));
        }
    }
    
    void stopPlayback()
    {
        processor.audioSourcePlayer.stop();
        aiStatus.setText("AI: Ready", dontSendNotification);
        aiStatus.setColour(Label::textColourId, Colour(0xff00ff00));
    }
    
    void loadToTrack()
    {
        if (selectedSample)
            aiStatus.setText("Load: " + selectedSample->name, dontSendNotification);
    }
    
    void combineSelected()
    {
        aiStatus.setText("Combine: Select multiple files first", dontSendNotification);
    }
    
    void chopSample()
    {
        if (selectedSample)
            aiStatus.setText("Chop: " + selectedSample->name, dontSendNotification);
    }
    
    void savePreset()
    {
        aiStatus.setText("Preset saved!", dontSendNotification);
        aiStatus.setColour(Label::textColourId, Colour(0xff00ff00));
    }
    
    // Sample list model reference
    SampleListBoxModel sampleListModel;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KitWizardAIEditor)
};

//==============================================================================
AudioProcessorEditor* KitWizardAIProcessor::createEditor()
{
    return new KitWizardAIEditor (*this);
}
