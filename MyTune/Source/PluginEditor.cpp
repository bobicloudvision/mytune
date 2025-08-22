#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MyTuneAudioProcessorEditor::MyTuneAudioProcessorEditor (MyTuneAudioProcessor& p)
    : AudioProcessorEditor (p), audioProcessor (p)
{
    setupUI();
    setSize (800, 600);
    
    // Start timer for updating pitch display
    startTimer (100); // Update every 100ms
}

MyTuneAudioProcessorEditor::~MyTuneAudioProcessorEditor()
{
    stopTimer();
}

//==============================================================================
void MyTuneAudioProcessorEditor::paint (juce::Graphics& g)
{
    // Fill background with a gradient
    auto area = getLocalBounds().toFloat();
    juce::ColourGradient gradient (juce::Colours::darkblue.darker (0.8f), 0, 0,
                                   juce::Colours::black, 0, area.getHeight(),
                                   false);
    g.setGradientFill (gradient);
    g.fillRect (area);
    
    // Draw title
    g.setColour (juce::Colours::white);
    g.setFont (juce::Font (juce::FontOptions().withHeight(32.0f).withStyle("Bold")));
    g.drawText ("MyTune - Real-time Autotune", getLocalBounds().removeFromTop (60),
                juce::Justification::centred, true);
    
    // Draw subtle border
    g.setColour (juce::Colours::white.withAlpha (0.3f));
    g.drawRect (getLocalBounds(), 2);
}

void MyTuneAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    auto margin = 20;
    area.reduce (margin, margin);
    
    // Title area (space for the title drawn in paint)
    area.removeFromTop (60);
    
    // Controls area
    auto controlsArea = area.removeFromTop (300);
    auto leftColumn = controlsArea.removeFromLeft (controlsArea.getWidth() / 2);
    auto rightColumn = controlsArea;
    
    // Left column - Main controls
    auto itemHeight = 40;
    auto spacing = 10;
    
    enableButton.setBounds (leftColumn.removeFromTop (itemHeight));
    leftColumn.removeFromTop (spacing);
    
    strengthLabel.setBounds (leftColumn.removeFromTop (20));
    strengthSlider.setBounds (leftColumn.removeFromTop (itemHeight));
    leftColumn.removeFromTop (spacing);
    
    speedLabel.setBounds (leftColumn.removeFromTop (20));
    speedSlider.setBounds (leftColumn.removeFromTop (itemHeight));
    
    // Right column - Key and scale
    keyLabel.setBounds (rightColumn.removeFromTop (20));
    keySelector.setBounds (rightColumn.removeFromTop (itemHeight));
    rightColumn.removeFromTop (spacing);
    
    scaleLabel.setBounds (rightColumn.removeFromTop (20));
    scaleSelector.setBounds (rightColumn.removeFromTop (itemHeight));
    rightColumn.removeFromTop (spacing * 2);
    
    // Pitch display
    pitchDisplay.setBounds (rightColumn.removeFromTop (itemHeight));
    rightColumn.removeFromTop (spacing);
    targetPitchDisplay.setBounds (rightColumn.removeFromTop (itemHeight));
}

//==============================================================================
void MyTuneAudioProcessorEditor::setupUI()
{
    // Enable button
    enableButton.setButtonText ("Autotune ON");
    enableButton.setToggleState (audioProcessor.isEnabled(), juce::dontSendNotification);
    enableButton.addListener (this);
    addAndMakeVisible (enableButton);
    
    // Strength slider
    strengthLabel.setText ("Strength", juce::dontSendNotification);
    strengthLabel.setJustificationType (juce::Justification::centredLeft);
    addAndMakeVisible (strengthLabel);
    
    strengthSlider.setRange (0.0, 1.0, 0.01);
    strengthSlider.setValue (audioProcessor.getStrength());
    strengthSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    strengthSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 60, 20);
    strengthSlider.addListener (this);
    addAndMakeVisible (strengthSlider);
    
    // Speed slider
    speedLabel.setText ("Speed", juce::dontSendNotification);
    speedLabel.setJustificationType (juce::Justification::centredLeft);
    addAndMakeVisible (speedLabel);
    
    speedSlider.setRange (0.1, 10.0, 0.1);
    speedSlider.setValue (audioProcessor.getCorrectionSpeed());
    speedSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    speedSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 60, 20);
    speedSlider.addListener (this);
    addAndMakeVisible (speedSlider);
    
    // Key selector
    keyLabel.setText ("Key", juce::dontSendNotification);
    keyLabel.setJustificationType (juce::Justification::centredLeft);
    addAndMakeVisible (keyLabel);
    
    keySelector.addItem ("C", 1);
    keySelector.addItem ("C#", 2);
    keySelector.addItem ("D", 3);
    keySelector.addItem ("D#", 4);
    keySelector.addItem ("E", 5);
    keySelector.addItem ("F", 6);
    keySelector.addItem ("F#", 7);
    keySelector.addItem ("G", 8);
    keySelector.addItem ("G#", 9);
    keySelector.addItem ("A", 10);
    keySelector.addItem ("A#", 11);
    keySelector.addItem ("B", 12);
    keySelector.setSelectedId (audioProcessor.getKey() + 1);
    keySelector.addListener (this);
    addAndMakeVisible (keySelector);
    
    // Scale selector
    scaleLabel.setText ("Scale", juce::dontSendNotification);
    scaleLabel.setJustificationType (juce::Justification::centredLeft);
    addAndMakeVisible (scaleLabel);
    
    scaleSelector.addItem ("Chromatic", 1);
    scaleSelector.addItem ("Major", 2);
    scaleSelector.addItem ("Minor", 3);
    scaleSelector.addItem ("Pentatonic", 4);
    scaleSelector.setSelectedId (audioProcessor.getScale() + 1);
    scaleSelector.addListener (this);
    addAndMakeVisible (scaleSelector);
    
    // Pitch display labels
    pitchDisplay.setText ("Detected: --", juce::dontSendNotification);
    pitchDisplay.setJustificationType (juce::Justification::centred);
    pitchDisplay.setColour (juce::Label::backgroundColourId, juce::Colours::darkgrey);
    pitchDisplay.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (pitchDisplay);
    
    targetPitchDisplay.setText ("Target: --", juce::dontSendNotification);
    targetPitchDisplay.setJustificationType (juce::Justification::centred);
    targetPitchDisplay.setColour (juce::Label::backgroundColourId, juce::Colours::darkblue);
    targetPitchDisplay.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (targetPitchDisplay);
}

void MyTuneAudioProcessorEditor::updatePitchDisplay()
{
    float detectedPitch = audioProcessor.getDetectedPitch();
    float targetPitch = audioProcessor.getTargetPitch();
    
    if (detectedPitch > 0.0f)
    {
        pitchDisplay.setText ("Detected: " + juce::String (detectedPitch, 1) + " Hz", 
                             juce::dontSendNotification);
    }
    else
    {
        pitchDisplay.setText ("Detected: --", juce::dontSendNotification);
    }
    
    if (targetPitch > 0.0f)
    {
        targetPitchDisplay.setText ("Target: " + juce::String (targetPitch, 1) + " Hz", 
                                   juce::dontSendNotification);
    }
    else
    {
        targetPitchDisplay.setText ("Target: --", juce::dontSendNotification);
    }
}

//==============================================================================
void MyTuneAudioProcessorEditor::sliderValueChanged (juce::Slider* slider)
{
    if (slider == &strengthSlider)
    {
        audioProcessor.setStrength (static_cast<float> (slider->getValue()));
    }
    else if (slider == &speedSlider)
    {
        audioProcessor.setCorrectionSpeed (static_cast<float> (slider->getValue()));
    }
}

void MyTuneAudioProcessorEditor::comboBoxChanged (juce::ComboBox* comboBox)
{
    if (comboBox == &keySelector)
    {
        audioProcessor.setKey (comboBox->getSelectedId() - 1);
    }
    else if (comboBox == &scaleSelector)
    {
        audioProcessor.setScale (comboBox->getSelectedId() - 1);
    }
}

void MyTuneAudioProcessorEditor::buttonClicked (juce::Button* button)
{
    if (button == &enableButton)
    {
        bool isEnabled = button->getToggleState();
        audioProcessor.setEnabled (isEnabled);
        button->setButtonText (isEnabled ? "Autotune ON" : "Autotune OFF");
    }
}

void MyTuneAudioProcessorEditor::timerCallback()
{
    updatePitchDisplay();
}
