#pragma once

#include <JuceHeader.h>
#include <vector>
#include <complex>

//==============================================================================
/**
    A pitch detection class using autocorrelation method for real-time audio processing.
    This class detects the fundamental frequency of incoming audio signals.
*/
class PitchDetector
{
public:
    PitchDetector();
    ~PitchDetector() = default;
    
    /** Initializes the pitch detector with the given sample rate and buffer size */
    void prepare (double sampleRate, int bufferSize);
    
    /** Processes audio and returns the detected pitch in Hz. Returns 0.0 if no pitch detected */
    float detectPitch (const float* audioData, int numSamples);
    
    /** Sets the minimum and maximum frequency range for pitch detection */
    void setFrequencyRange (float minFreq, float maxFreq);
    
private:
    double sampleRate = 44100.0;
    int bufferSize = 512;
    float minFrequency = 80.0f;   // Low E on guitar
    float maxFrequency = 800.0f;  // Roughly G5
    
    std::vector<float> inputBuffer;
    std::vector<float> autocorrelationBuffer;
    
    /** Performs autocorrelation on the input buffer */
    void performAutocorrelation (const float* input, int length);
    
    /** Finds the peak in the autocorrelation result */
    int findAutocorrelationPeak (int minPeriod, int maxPeriod);
    
    /** Applies a simple low-pass filter to smooth pitch detection */
    float smoothPitch (float newPitch);
    
    float previousPitch = 0.0f;
    float smoothingFactor = 0.8f;
};
