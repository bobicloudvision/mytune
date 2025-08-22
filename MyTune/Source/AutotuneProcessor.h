#pragma once

#include <JuceHeader.h>
#include "PitchDetector.h"
#include "PitchShifter.h"
#include <vector>

//==============================================================================
/**
    Main autotune processor that combines pitch detection and correction.
    This class provides a complete autotune effect with configurable parameters.
*/
class AutotuneProcessor
{
public:
    AutotuneProcessor();
    ~AutotuneProcessor() = default;
    
    /** Initializes the autotune processor */
    void prepare (double sampleRate, int bufferSize);
    
    /** Processes a block of audio samples */
    void processBlock (juce::AudioBuffer<float>& buffer);
    
    /** Sets the autotune strength (0.0 = off, 1.0 = full correction) */
    void setStrength (float strength) { autotuneStrength = juce::jlimit (0.0f, 1.0f, strength); }
    
    /** Sets the target key/scale for pitch correction */
    void setKey (int key) { targetKey = key % 12; }
    
    /** Sets the scale type (0 = chromatic, 1 = major, 2 = minor, 3 = pentatonic) */
    void setScale (int scale) { scaleType = juce::jlimit (0, 3, scale); }
    
    /** Sets the correction speed (how quickly pitch snaps to target) */
    void setCorrectionSpeed (float speed) { correctionSpeed = juce::jlimit (0.1f, 10.0f, speed); }
    
    /** Enables/disables the autotune effect */
    void setEnabled (bool enabled) { enabledFlag = enabled; }
    
    /** Gets the currently detected pitch */
    float getDetectedPitch() const { return detectedPitch; }
    
    /** Gets the target pitch being corrected to */
    float getTargetPitch() const { return targetPitch; }
    
    /** Gets the current strength setting */
    float getStrength() const { return autotuneStrength; }
    
    /** Gets the current key setting */
    int getKey() const { return targetKey; }
    
    /** Gets the current scale setting */
    int getScale() const { return scaleType; }
    
    /** Gets the current correction speed setting */
    float getCorrectionSpeed() const { return correctionSpeed; }
    
    /** Gets the enabled state */
    bool isEnabled() const { return enabledFlag; }
    
private:
    PitchDetector pitchDetector;
    PitchShifter pitchShifter;
    
    double sampleRate = 44100.0;
    bool enabledFlag = true;
    float autotuneStrength = 0.8f;
    int targetKey = 0; // C
    int scaleType = 1; // Major scale
    float correctionSpeed = 2.0f;
    
    float detectedPitch = 0.0f;
    float targetPitch = 0.0f;
    float currentPitchRatio = 1.0f;
    
    // Scale definitions
    static const std::vector<bool> chromaticScale;
    static const std::vector<bool> majorScale;
    static const std::vector<bool> minorScale;
    static const std::vector<bool> pentatonicScale;
    
    /** Calculates the nearest pitch in the selected scale */
    float findNearestScalePitch (float inputPitch);
    
    /** Converts frequency to MIDI note number */
    float frequencyToMidi (float frequency);
    
    /** Converts MIDI note number to frequency */
    float midiToFrequency (float midiNote);
    
    /** Gets the scale pattern based on current scale type */
    const std::vector<bool>& getCurrentScale() const;
    
    /** Smooths the pitch ratio changes to avoid artifacts */
    float smoothPitchRatio (float newRatio);
};
