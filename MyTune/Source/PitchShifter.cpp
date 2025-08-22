#include "PitchShifter.h"
#include <algorithm>

//==============================================================================
PitchShifter::PitchShifter()
{
}

void PitchShifter::prepare (double newSampleRate, int newBufferSize)
{
    sampleRate = newSampleRate;
    bufferSize = newBufferSize;
    
    // Initialize delay buffer (make it larger for pitch shifting range)
    delayBuffer.resize (bufferSize * 4, 0.0f);
    
    writePos = 0;
    readPos = 0.0f;
    
    // Calculate crossfade samples
    crossfadeSamples = static_cast<int> (crossfadeLength * sampleRate);
}

void PitchShifter::processBlock (float* audioData, int numSamples, float pitchRatio)
{
    for (int i = 0; i < numSamples; ++i)
    {
        // Write input to delay buffer
        delayBuffer[writePos] = audioData[i];
        
        // Read from delay buffer with interpolation
        float output = interpolate (readPos);
        
        // Simple pitch shifting by changing read speed
        // When pitchRatio > 1.0, we read faster (higher pitch)
        // When pitchRatio < 1.0, we read slower (lower pitch)
        readPos += pitchRatio;
        
        // Wrap read position
        while (readPos >= static_cast<float> (delayBuffer.size()))
            readPos -= static_cast<float> (delayBuffer.size());
        while (readPos < 0.0f)
            readPos += static_cast<float> (delayBuffer.size());
        
        // Apply simple smoothing to reduce artifacts
        static float lastOutput = 0.0f;
        output = 0.9f * lastOutput + 0.1f * output;
        lastOutput = output;
        
        audioData[i] = output;
        
        // Advance write position
        writePos = (writePos + 1) % static_cast<int> (delayBuffer.size());
    }
}

float PitchShifter::interpolate (float fractionalIndex)
{
    int index1 = static_cast<int> (fractionalIndex);
    int index2 = (index1 + 1) % static_cast<int> (delayBuffer.size());
    float fraction = fractionalIndex - static_cast<float> (index1);
    
    // Linear interpolation
    return delayBuffer[index1] * (1.0f - fraction) + delayBuffer[index2] * fraction;
}
