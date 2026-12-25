#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

namespace
{
    constexpr float wetMix = 0.5f;
}

juce::AudioProcessorValueTreeState::ParameterLayout
GranularAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "GRAIN_SIZE", 1 },
        "Grain Size",
        juce::NormalisableRange<float>(5.0f, 500.0f, 0.1f, 0.5f),
        80.0f,
        juce::AudioParameterFloatAttributes().withLabel("ms")));

    return layout;
}

GranularAudioProcessor::GranularAudioProcessor()
    : juce::AudioProcessor(BusesProperties()
          .withInput("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "GranularAudioParameters", createParameterLayout())
{
    grainSizeParameter = parameters.getRawParameterValue("GRAIN_SIZE");
}

void GranularAudioProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;
    captureBufferLength = juce::jmax(2, (int) std::ceil(currentSampleRate * captureBufferSeconds));
    safetyDelaySamples = juce::jmax(1, (int) std::ceil(currentSampleRate * 0.010));

    captureBuffer.assign((size_t) getTotalNumInputChannels(),
                         std::vector<float>((size_t) captureBufferLength, 0.0f));

    captureWritePosition = 0;
    samplesUntilNextGrain = 0;
    randomGenerator.setSeedRandomly();
    for (auto& grain : grains)
        grain = {};
}

void GranularAudioProcessor::releaseResources()
{
    captureBuffer.clear();
    captureBufferLength = 0;
    for (auto& grain : grains)
        grain = {};
}

bool GranularAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto output = layouts.getMainOutputChannelSet();

    if (output != juce::AudioChannelSet::mono()
        && output != juce::AudioChannelSet::stereo())
        return false;

    return layouts.getMainInputChannelSet() == output;
}

void GranularAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused(midiMessages);

    const int inputChannels = getTotalNumInputChannels();
    const int outputChannels = getTotalNumOutputChannels();
    const int numberOfSamples = buffer.getNumSamples();

    for (int channel = inputChannels; channel < outputChannels; ++channel)
        buffer.clear(channel, 0, numberOfSamples);

    if (captureBufferLength <= 0 || captureBuffer.empty() || grainSizeParameter == nullptr)
        return;

    const float grainSizeMs = grainSizeParameter->load();
    const int maximumGrainLength = juce::jlimit(
        1,
        captureBufferLength - safetyDelaySamples - 1,
        (int) std::round(currentSampleRate * (double) grainSizeMs * 0.001));
    const int minimumGrainLength = juce::jmax(1, maximumGrainLength / 2);

    // Spawn cadence is based on the maximum size; each grain gets its own random duration.
    const int spawnInterval = juce::jmax(1, maximumGrainLength / 4);

    for (int sample = 0; sample < numberOfSamples; ++sample)
    {
        float dryLeft = buffer.getSample(0, sample);
        float dryRight = inputChannels > 1 ? buffer.getSample(1, sample) : dryLeft;

        // Capture the incoming signal before reading older material from the ring buffer.
        for (int channel = 0; channel < inputChannels; ++channel)
            captureBuffer[(size_t) channel][(size_t) captureWritePosition]
                = buffer.getSample(channel, sample);

        if (samplesUntilNextGrain <= 0)
        {
            for (auto& grain : grains)
            {
                if (!grain.active)
                {
                    const int durationRange = maximumGrainLength - minimumGrainLength + 1;
                    const int randomizedGrainLength =
                        minimumGrainLength + randomGenerator.nextInt(durationRange);

                    grain.active = true;
                    grain.age = 0;
                    grain.length = randomizedGrainLength;
                    grain.startPosition = captureWritePosition - randomizedGrainLength - safetyDelaySamples;
                    while (grain.startPosition < 0)
                        grain.startPosition += captureBufferLength;
                    grain.startPosition %= captureBufferLength;
                    break;
                }
            }
            samplesUntilNextGrain = spawnInterval;
        }
        --samplesUntilNextGrain;

        float wetLeft = 0.0f;
        float wetRight = 0.0f;
        float windowSum = 0.0f;

        for (auto& grain : grains)
        {
            if (!grain.active)
                continue;

            const float phase = (float) grain.age / (float) juce::jmax(1, grain.length - 1);
            const float window = 0.5f - 0.5f * std::cos(juce::MathConstants<float>::twoPi * phase);
            const int readPosition = (grain.startPosition + grain.age) % captureBufferLength;

            wetLeft += captureBuffer[0][(size_t) readPosition] * window;
            if (inputChannels > 1)
                wetRight += captureBuffer[1][(size_t) readPosition] * window;
            else
                wetRight += captureBuffer[0][(size_t) readPosition] * window;

            windowSum += window;

            ++grain.age;
            if (grain.age >= grain.length)
                grain.active = false;
        }

        if (windowSum > 0.0001f)
        {
            wetLeft /= windowSum;
            wetRight /= windowSum;
        }
        else
        {
            wetLeft = dryLeft;
            wetRight = dryRight;
        }

        buffer.setSample(0, sample, dryLeft * (1.0f - wetMix) + wetLeft * wetMix);
        if (outputChannels > 1)
            buffer.setSample(1, sample, dryRight * (1.0f - wetMix) + wetRight * wetMix);

        captureWritePosition = (captureWritePosition + 1) % captureBufferLength;
    }
}

juce::AudioProcessorEditor* GranularAudioProcessor::createEditor()
{
    return new GranularAudioEditor(*this);
}

bool GranularAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String GranularAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool GranularAudioProcessor::acceptsMidi() const
{
    return false;
}

bool GranularAudioProcessor::producesMidi() const
{
    return false;
}

bool GranularAudioProcessor::isMidiEffect() const
{
    return false;
}

double GranularAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int GranularAudioProcessor::getNumPrograms()
{
    return 1;
}

int GranularAudioProcessor::getCurrentProgram()
{
    return 0;
}

void GranularAudioProcessor::setCurrentProgram(int)
{
}

const juce::String GranularAudioProcessor::getProgramName(int)
{
    return {};
}

void GranularAudioProcessor::changeProgramName(int, const juce::String&)
{
}

void GranularAudioProcessor::getStateInformation(juce::MemoryBlock& destinationData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destinationData);
}

void GranularAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GranularAudioProcessor();
}
