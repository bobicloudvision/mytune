#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MyTuneAudioProcessor::MyTuneAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
    // Add parameters
    addParameter (strengthParameter = new juce::AudioParameterFloat ("strength", "Strength", 0.0f, 1.0f, 0.8f));
    addParameter (keyParameter = new juce::AudioParameterFloat ("key", "Key", 0.0f, 11.0f, 0.0f));
    addParameter (scaleParameter = new juce::AudioParameterFloat ("scale", "Scale", 0.0f, 3.0f, 1.0f));
    addParameter (speedParameter = new juce::AudioParameterFloat ("speed", "Speed", 0.1f, 10.0f, 2.0f));
    addParameter (enabledParameter = new juce::AudioParameterFloat ("enabled", "Enabled", 0.0f, 1.0f, 1.0f));
}

MyTuneAudioProcessor::~MyTuneAudioProcessor()
{
}

//==============================================================================
const juce::String MyTuneAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool MyTuneAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool MyTuneAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool MyTuneAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double MyTuneAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int MyTuneAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int MyTuneAudioProcessor::getCurrentProgram()
{
    return 0;
}

void MyTuneAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String MyTuneAudioProcessor::getProgramName (int index)
{
    return {};
}

void MyTuneAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void MyTuneAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    autotuneProcessor.prepare (sampleRate, samplesPerBlock);
}

void MyTuneAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool MyTuneAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void MyTuneAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear any output channels that don't contain input data
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Update autotune parameters from plugin parameters
    autotuneProcessor.setStrength (strengthParameter->get());
    autotuneProcessor.setKey (static_cast<int> (keyParameter->get()));
    autotuneProcessor.setScale (static_cast<int> (scaleParameter->get()));
    autotuneProcessor.setCorrectionSpeed (speedParameter->get());
    autotuneProcessor.setEnabled (enabledParameter->get() > 0.5f);

    // Process the audio
    autotuneProcessor.processBlock (buffer);
}

//==============================================================================
bool MyTuneAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* MyTuneAudioProcessor::createEditor()
{
    return new MyTuneAudioProcessorEditor (*this);
}

//==============================================================================
void MyTuneAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
    
    auto state = juce::ValueTree ("MyTuneState");
    state.setProperty ("strength", strengthParameter->get(), nullptr);
    state.setProperty ("key", keyParameter->get(), nullptr);
    state.setProperty ("scale", scaleParameter->get(), nullptr);
    state.setProperty ("speed", speedParameter->get(), nullptr);
    state.setProperty ("enabled", enabledParameter->get(), nullptr);
    
    auto xml = state.createXml();
    copyXmlToBinary (*xml, destData);
}

void MyTuneAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
    
    auto xmlState = getXmlFromBinary (data, sizeInBytes);
    if (xmlState != nullptr)
    {
        auto state = juce::ValueTree::fromXml (*xmlState);
        if (state.isValid())
        {
            *strengthParameter = state.getProperty ("strength", 0.8f);
            *keyParameter = state.getProperty ("key", 0.0f);
            *scaleParameter = state.getProperty ("scale", 1.0f);
            *speedParameter = state.getProperty ("speed", 2.0f);
            *enabledParameter = state.getProperty ("enabled", 1.0f);
        }
    }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MyTuneAudioProcessor();
}
