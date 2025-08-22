#pragma once

#include <JuceHeader.h>
#include "AutotuneProcessor.h"

//==============================================================================
/**
    This is the main plugin processor class for the MyTune autotune effect.
*/
class MyTuneAudioProcessor : public juce::AudioProcessor
{
public:
    //==============================================================================
    MyTuneAudioProcessor();
    ~MyTuneAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================
    // Parameter access for the editor
    float getStrength() const { return autotuneProcessor.getStrength(); }
    void setStrength (float strength) { autotuneProcessor.setStrength (strength); }
    
    int getKey() const { return autotuneProcessor.getKey(); }
    void setKey (int key) { autotuneProcessor.setKey (key); }
    
    int getScale() const { return autotuneProcessor.getScale(); }
    void setScale (int scale) { autotuneProcessor.setScale (scale); }
    
    float getCorrectionSpeed() const { return autotuneProcessor.getCorrectionSpeed(); }
    void setCorrectionSpeed (float speed) { autotuneProcessor.setCorrectionSpeed (speed); }
    
    bool isEnabled() const { return autotuneProcessor.isEnabled(); }
    void setEnabled (bool enabled) { autotuneProcessor.setEnabled (enabled); }
    
    float getDetectedPitch() const { return autotuneProcessor.getDetectedPitch(); }
    float getTargetPitch() const { return autotuneProcessor.getTargetPitch(); }

private:
    //==============================================================================
    AutotuneProcessor autotuneProcessor;
    
    // Parameters
    juce::AudioParameterFloat* strengthParameter = nullptr;
    juce::AudioParameterFloat* keyParameter = nullptr;
    juce::AudioParameterFloat* scaleParameter = nullptr;
    juce::AudioParameterFloat* speedParameter = nullptr;
    juce::AudioParameterFloat* enabledParameter = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MyTuneAudioProcessor)
};
