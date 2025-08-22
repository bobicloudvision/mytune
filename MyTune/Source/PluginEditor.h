#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
    This is the editor component for the MyTune autotune plugin.
*/
class MyTuneAudioProcessorEditor : public juce::AudioProcessorEditor,
                                   public juce::Slider::Listener,
                                   public juce::ComboBox::Listener,
                                   public juce::Button::Listener,
                                   public juce::Timer
{
public:
    MyTuneAudioProcessorEditor (MyTuneAudioProcessor&);
    ~MyTuneAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;
    
    // Listener callbacks
    void sliderValueChanged (juce::Slider* slider) override;
    void comboBoxChanged (juce::ComboBox* comboBox) override;
    void buttonClicked (juce::Button* button) override;
    
    // Timer callback for updating display
    void timerCallback() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    MyTuneAudioProcessor& audioProcessor;
    
    // UI Components
    juce::Slider strengthSlider;
    juce::Label strengthLabel;
    juce::ComboBox keySelector;
    juce::Label keyLabel;
    juce::ComboBox scaleSelector;
    juce::Label scaleLabel;
    juce::Slider speedSlider;
    juce::Label speedLabel;
    juce::ToggleButton enableButton;
    
    // Visual feedback
    juce::Label pitchDisplay;
    juce::Label targetPitchDisplay;
    
    // Setup methods
    void setupUI();
    void updatePitchDisplay();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MyTuneAudioProcessorEditor)
};
