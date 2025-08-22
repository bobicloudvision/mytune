#pragma once

#include <JuceHeader.h>
#include <vector>
#include <cmath>

//==============================================================================
/**
    A simple pitch shifter class using time-domain pitch shifting.
    This class can shift the pitch of audio while preserving the time duration.
*/
class PitchShifter
{
public:
    PitchShifter();
    ~PitchShifter() = default;
    
    /** Initializes the pitch shifter with the given sample rate */
    void prepare (double sampleRate, int bufferSize = 512);
    
    /** Processes audio with the given pitch shift ratio (1.0 = no change, 2.0 = one octave up) */
    void processBlock (float* audioData, int numSamples, float pitchRatio);
    
private:
    double sampleRate = 44100.0;
    int bufferSize = 512;
    
    // Ring buffer for delay line
    std::vector<float> delayBuffer;
    int writePos = 0;
    float readPos = 0.0f;
    
    // Crossfade parameters
    float crossfadeLength = 0.01f; // 10ms crossfade
    int crossfadeSamples = 0;
    
    /** Linear interpolation for fractional delay */
    float interpolate (float fractionalIndex);
};
