#include "AutotuneProcessor.h"
#include <cmath>

//==============================================================================
// Scale definitions (true = note is in scale)
const std::vector<bool> AutotuneProcessor::chromaticScale = {
    true, true, true, true, true, true, true, true, true, true, true, true
};

const std::vector<bool> AutotuneProcessor::majorScale = {
    true, false, true, false, true, true, false, true, false, true, false, true
};

const std::vector<bool> AutotuneProcessor::minorScale = {
    true, false, true, true, false, true, false, true, true, false, true, false
};

const std::vector<bool> AutotuneProcessor::pentatonicScale = {
    true, false, true, false, true, false, false, true, false, true, false, false
};

//==============================================================================
AutotuneProcessor::AutotuneProcessor()
{
}

void AutotuneProcessor::prepare (double newSampleRate, int bufferSize)
{
    sampleRate = newSampleRate;
    
    pitchDetector.prepare (sampleRate, bufferSize);
    pitchShifter.prepare (sampleRate, 1024);
    
    // Set pitch detection range for vocals (roughly C3 to C6)
    pitchDetector.setFrequencyRange (130.0f, 1050.0f);
}

void AutotuneProcessor::processBlock (juce::AudioBuffer<float>& buffer)
{
    if (!enabledFlag)
        return;
    
    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();
    
    // Process each channel
    for (int channel = 0; channel < numChannels; ++channel)
    {
        float* channelData = buffer.getWritePointer (channel);
        
        // Detect pitch on the first channel (or mono)
        if (channel == 0)
        {
            detectedPitch = pitchDetector.detectPitch (channelData, numSamples);
            
            if (detectedPitch > 0.0f)
            {
                // Find the nearest pitch in the selected scale
                targetPitch = findNearestScalePitch (detectedPitch);
                
                // Calculate pitch ratio needed for correction
                float idealRatio = targetPitch / detectedPitch;
                
                // Apply autotune strength
                float correctionRatio = 1.0f + (idealRatio - 1.0f) * autotuneStrength;
                
                // Smooth the pitch ratio to avoid abrupt changes
                currentPitchRatio = smoothPitchRatio (correctionRatio);
            }
            else
            {
                // No pitch detected, gradually return to unity
                currentPitchRatio = smoothPitchRatio (1.0f);
            }
        }
        
        // Apply pitch correction
        if (std::abs (currentPitchRatio - 1.0f) > 0.001f) // Only process if correction is needed
        {
            pitchShifter.processBlock (channelData, numSamples, currentPitchRatio);
        }
    }
}

float AutotuneProcessor::findNearestScalePitch (float inputPitch)
{
    if (inputPitch <= 0.0f)
        return inputPitch;
    
    // Convert to MIDI note number
    float midiNote = frequencyToMidi (inputPitch);
    
    // Get the current scale pattern
    const auto& scale = getCurrentScale();
    
    // Find the nearest note in the scale
    int baseNote = static_cast<int> (std::round (midiNote));
    int octave = baseNote / 12;
    int noteInOctave = baseNote % 12;
    
    // Adjust for the target key
    noteInOctave = (noteInOctave - targetKey + 12) % 12;
    
    // Find the nearest scale note
    int nearestScaleNote = noteInOctave;
    int minDistance = 12;
    
    for (int i = 0; i < 12; ++i)
    {
        if (scale[i])
        {
            int distance = std::min (std::abs (i - noteInOctave), 12 - std::abs (i - noteInOctave));
            if (distance < minDistance)
            {
                minDistance = distance;
                nearestScaleNote = i;
            }
        }
    }
    
    // Convert back to MIDI note number and then to frequency
    int correctedMidiNote = octave * 12 + nearestScaleNote + targetKey;
    return midiToFrequency (static_cast<float> (correctedMidiNote));
}

float AutotuneProcessor::frequencyToMidi (float frequency)
{
    return 69.0f + 12.0f * std::log2 (frequency / 440.0f);
}

float AutotuneProcessor::midiToFrequency (float midiNote)
{
    return 440.0f * std::pow (2.0f, (midiNote - 69.0f) / 12.0f);
}

const std::vector<bool>& AutotuneProcessor::getCurrentScale() const
{
    switch (scaleType)
    {
        case 0: return chromaticScale;
        case 1: return majorScale;
        case 2: return minorScale;
        case 3: return pentatonicScale;
        default: return majorScale;
    }
}

float AutotuneProcessor::smoothPitchRatio (float newRatio)
{
    // Exponential smoothing based on correction speed
    float smoothingFactor = std::exp (-correctionSpeed / (sampleRate / 1000.0f)); // Adjust based on sample rate
    return smoothingFactor * currentPitchRatio + (1.0f - smoothingFactor) * newRatio;
}
