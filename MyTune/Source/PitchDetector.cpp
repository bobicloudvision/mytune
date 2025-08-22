#include "PitchDetector.h"
#include <algorithm>
#include <cmath>

//==============================================================================
PitchDetector::PitchDetector()
{
}

void PitchDetector::prepare (double newSampleRate, int newBufferSize)
{
    sampleRate = newSampleRate;
    bufferSize = newBufferSize;
    
    inputBuffer.resize (bufferSize);
    autocorrelationBuffer.resize (bufferSize);
    
    std::fill (inputBuffer.begin(), inputBuffer.end(), 0.0f);
    std::fill (autocorrelationBuffer.begin(), autocorrelationBuffer.end(), 0.0f);
}

float PitchDetector::detectPitch (const float* audioData, int numSamples)
{
    if (numSamples <= 0 || audioData == nullptr)
        return 0.0f;
    
    // Copy input data to our buffer
    int samplesToProcess = std::min (numSamples, bufferSize);
    std::copy (audioData, audioData + samplesToProcess, inputBuffer.data());
    
    // Perform autocorrelation
    performAutocorrelation (inputBuffer.data(), samplesToProcess);
    
    // Calculate period range based on frequency range
    int minPeriod = static_cast<int> (sampleRate / maxFrequency);
    int maxPeriod = static_cast<int> (sampleRate / minFrequency);
    
    // Clamp to buffer bounds
    minPeriod = std::max (minPeriod, 1);
    maxPeriod = std::min (maxPeriod, samplesToProcess / 2);
    
    if (minPeriod >= maxPeriod)
        return 0.0f;
    
    // Find the peak in autocorrelation
    int peakIndex = findAutocorrelationPeak (minPeriod, maxPeriod);
    
    if (peakIndex <= 0)
        return 0.0f;
    
    // Convert period to frequency
    float detectedPitch = static_cast<float> (sampleRate) / peakIndex;
    
    // Apply smoothing
    return smoothPitch (detectedPitch);
}

void PitchDetector::setFrequencyRange (float minFreq, float maxFreq)
{
    minFrequency = minFreq;
    maxFrequency = maxFreq;
}

void PitchDetector::performAutocorrelation (const float* input, int length)
{
    // Simple autocorrelation implementation
    for (int lag = 0; lag < length; ++lag)
    {
        float sum = 0.0f;
        for (int i = 0; i < length - lag; ++i)
        {
            sum += input[i] * input[i + lag];
        }
        autocorrelationBuffer[lag] = sum;
    }
}

int PitchDetector::findAutocorrelationPeak (int minPeriod, int maxPeriod)
{
    float maxValue = 0.0f;
    int peakIndex = 0;
    
    // Find the maximum value in the specified range
    for (int i = minPeriod; i < maxPeriod && i < static_cast<int> (autocorrelationBuffer.size()); ++i)
    {
        if (autocorrelationBuffer[i] > maxValue)
        {
            maxValue = autocorrelationBuffer[i];
            peakIndex = i;
        }
    }
    
    // Only return the peak if it's significant enough
    float threshold = autocorrelationBuffer[0] * 0.3f; // 30% of the zero-lag value
    if (maxValue > threshold)
        return peakIndex;
    
    return 0;
}

float PitchDetector::smoothPitch (float newPitch)
{
    if (previousPitch == 0.0f)
    {
        previousPitch = newPitch;
        return newPitch;
    }
    
    // Apply exponential smoothing
    float smoothedPitch = smoothingFactor * previousPitch + (1.0f - smoothingFactor) * newPitch;
    previousPitch = smoothedPitch;
    
    return smoothedPitch;
}
