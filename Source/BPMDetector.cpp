#include "BPMDetector.h"

BPMDetector::BPMDetector()
    : confidence(0.0f), analyzing(false)
{
}

BPMDetector::~BPMDetector()
{
}

double BPMDetector::detectBPM(const juce::File& audioFile, juce::AudioFormatManager& formatManager)
{
    analyzing = true;
    confidence = 0.0f;

    // Create reader for the audio file
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(audioFile));

    if (reader == nullptr)
    {
        analyzing = false;
        return 0.0;
    }

    double sampleRate = reader->sampleRate;
    int numChannels = reader->numChannels;

double maxSamples = sampleRate * 30.0;
double fileSamples = static_cast<double>(reader->lengthInSamples);
int samplesToRead = static_cast<int>(maxSamples < fileSamples ? maxSamples : fileSamples);

    // Create buffer for audio data
    juce::AudioBuffer<float> audioBuffer(numChannels, samplesToRead);
    reader->read(&audioBuffer, 0, samplesToRead, 0, true, true);

    // Convert to mono if stereo
    if (numChannels > 1)
    {
        for (int i = 0; i < samplesToRead; ++i)
        {
            float monoSample = 0.0f;
            for (int ch = 0; ch < numChannels; ++ch)
            {
                monoSample += audioBuffer.getSample(ch, i);
            }
            audioBuffer.setSample(0, i, monoSample / numChannels);
        }
    }

    // Apply band-pass filter (focus on 60-180 BPM range)
    applyBandPassFilter(audioBuffer, sampleRate);

    // Calculate energy envelope (onset detection)
int windowSize = 512;
int hopSize = 256;
std::vector<float> energyEnvelope;

for (int i = 0; i < samplesToRead - windowSize; i += hopSize)
{
    float energy = calculateEnergy(audioBuffer.getReadPointer(0) + i, windowSize);
    energyEnvelope.push_back(energy);
}

double secondsPerFrame = (double)hopSize / sampleRate;
double framesPerBeat60  = 1.0 / (secondsPerFrame * 60.0  / 60.0);
double framesPerBeat180 = 1.0 / (secondsPerFrame * 180.0 / 60.0);

int minLag = juce::jmax(1, static_cast<int>(framesPerBeat180));
int maxLag = static_cast<int>(framesPerBeat60);

if (minLag >= maxLag || maxLag <= 0 || 
    maxLag >= static_cast<int>(energyEnvelope.size()))
{
    analyzing = false;
    return 0.0;
}

    std::vector<float> autocorrData;
    for (int lag = minLag; lag < maxLag && lag < static_cast<int>(energyEnvelope.size()); ++lag)
    {
        float autocorr = 0.0f;
        int validSamples = 0;

        for (int i = 0; i < static_cast<int>(energyEnvelope.size()) - lag; ++i)
        {
            autocorr += energyEnvelope[i] * energyEnvelope[i + lag];
            validSamples++;
        }

        if (validSamples > 0)
            autocorr /= validSamples;

        autocorrData.push_back(autocorr);
    }

    // Find BPM from peaks
double envelopeDuration = static_cast<double>(samplesToRead) / sampleRate;
double effectiveSampleRate = static_cast<double>(energyEnvelope.size()) / envelopeDuration;
double detectedBPM = findBPMFromPeaks(autocorrData, effectiveSampleRate);

    // Calculate confidence based on autocorrelation peak strength
    if (!autocorrData.empty())
    {
        float maxAutocorr = *std::max_element(autocorrData.begin(), autocorrData.end());
        float avgAutocorr = std::accumulate(autocorrData.begin(), autocorrData.end(), 0.0f) / autocorrData.size();
        confidence = juce::jlimit(0.0f, 1.0f, (maxAutocorr - avgAutocorr) / maxAutocorr);
    }

    analyzing = false;
    return detectedBPM;
}

float BPMDetector::calculateAutocorrelation(const float* buffer, int bufferSize, int lag)
{
    float autocorr = 0.0f;

    for (int i = 0; i < bufferSize - lag; ++i)
    {
        autocorr += buffer[i] * buffer[i + lag];
    }

    return autocorr / (bufferSize - lag);
}

double BPMDetector::findBPMFromPeaks(const std::vector<float>& autocorrData, double sampleRate)
{
    if (autocorrData.empty())
        return 0.0;

    // Find the strongest peak
    float maxPeak = -1.0f;
    int maxPeakIndex = 0;

    // Look for peaks (local maxima)
    for (int i = 1; i < static_cast<int>(autocorrData.size()) - 1; ++i)
    {
        if (autocorrData[i] > autocorrData[i - 1] &&
            autocorrData[i] > autocorrData[i + 1] &&
            autocorrData[i] > maxPeak)
        {
            maxPeak = autocorrData[i];
            maxPeakIndex = i;
        }
    }

    // Convert peak position to BPM
    // Peak index represents lag in samples at the effective sample rate
    double lagInSeconds = maxPeakIndex / sampleRate;

    if (lagInSeconds > 0)
    {
        double beatsPerSecond = 1.0 / lagInSeconds;
        double bpm = beatsPerSecond * 60.0;

        // Ensure BPM is in reasonable range (60-180)
        // If detected BPM is outside range, try doubling or halving
        while (bpm < 60.0 && bpm > 0)
            bpm *= 2.0;

        while (bpm > 180.0)
            bpm /= 2.0;

        return bpm;
    }

    return 0.0;
}

void BPMDetector::applyBandPassFilter(juce::AudioBuffer<float>& buffer, double sampleRate)
{
    // Simple band-pass filter to focus on rhythmic content (100 Hz - 400 Hz)
    // This helps isolate kick drums and bass which define the beat

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = buffer.getNumSamples();
    spec.numChannels = 1;

    // Low-pass filter at 400 Hz
    juce::dsp::IIR::Filter<float> lowPass;
    lowPass.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, 400.0f);
    lowPass.prepare(spec);

    // High-pass filter at 100 Hz
    juce::dsp::IIR::Filter<float> highPass;
    highPass.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighPass(sampleRate, 100.0f);
    highPass.prepare(spec);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);

    lowPass.process(context);
    highPass.process(context);
}

float BPMDetector::calculateEnergy(const float* buffer, int numSamples)
{
    float energy = 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        energy += buffer[i] * buffer[i];
    }

    return std::sqrt(energy / numSamples);
}