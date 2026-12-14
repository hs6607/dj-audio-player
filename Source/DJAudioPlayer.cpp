#include "DJAudioPlayer.h"
#include "VUMeter.h"

DJAudioPlayer::DJAudioPlayer(juce::AudioFormatManager& _formatManager)
    : formatManager(_formatManager)
{
}

DJAudioPlayer::~DJAudioPlayer()
{
}

void DJAudioPlayer::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    resampleSource .prepareToPlay(samplesPerBlockExpected, sampleRate);
    equaliser      .prepare(sampleRate, samplesPerBlockExpected, 2);
}

void DJAudioPlayer::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    resampleSource.getNextAudioBlock(bufferToFill);
    equaliser.process(*bufferToFill.buffer);

    // Feed VU meter with the mixed-down level (channel 0 is sufficient)
    if (vuMeter != nullptr && bufferToFill.buffer->getNumChannels() > 0)
    {
        vuMeter->pushSamples(
            bufferToFill.buffer->getReadPointer(0, bufferToFill.startSample),
            bufferToFill.numSamples);
    }
}

void DJAudioPlayer::releaseResources()
{
    transportSource.releaseResources();
    resampleSource .releaseResources();
}

void DJAudioPlayer::loadURL(juce::URL audioURL)
{
    auto* reader = formatManager.createReaderFor(audioURL.createInputStream(false));

    if (reader != nullptr)
    {
        std::unique_ptr<juce::AudioFormatReaderSource> newSource(
            new juce::AudioFormatReaderSource(reader, true));

        transportSource.setSource(newSource.get(), 0, nullptr, reader->sampleRate);
        readerSource.reset(newSource.release());

        currentTrackPath = audioURL.getLocalFile().getFullPathName();
    }
}

void DJAudioPlayer::start()              { transportSource.start(); }
void DJAudioPlayer::stop()               { transportSource.stop(); }

void DJAudioPlayer::setPosition(double posInSecs)
{
    transportSource.setPosition(posInSecs);
}

void DJAudioPlayer::setPositionRelative(double pos)
{
    if (pos < 0.0 || pos > 1.0) return;
    setPosition(transportSource.getLengthInSeconds() * pos);
}

void DJAudioPlayer::setGain(double gain)
{
    if (gain < 0.0 || gain > 1.0) return;
    transportSource.setGain((float)gain);
}

void DJAudioPlayer::setSpeed(double ratio)
{
    if (ratio < 0.0 || ratio > 100.0) return;
    resampleSource.setResamplingRatio(ratio);
}

double DJAudioPlayer::getPositionRelative()
{
    double len = transportSource.getLengthInSeconds();
    if (len <= 0.0) return 0.0;
    return transportSource.getCurrentPosition() / len;
}

double DJAudioPlayer::getLengthInSeconds()
{
    return transportSource.getLengthInSeconds();
}

double DJAudioPlayer::getPosition()
{
    return transportSource.getCurrentPosition();
}

juce::String DJAudioPlayer::getCurrentTrackPath()
{
    return currentTrackPath;
}

void DJAudioPlayer::setLowEQ (float gainDB) { equaliser.setLowGain (gainDB); }
void DJAudioPlayer::setMidEQ (float gainDB) { equaliser.setMidGain (gainDB); }
void DJAudioPlayer::setHighEQ(float gainDB) { equaliser.setHighGain(gainDB); }
void DJAudioPlayer::resetEQ ()              { equaliser.reset(); }
