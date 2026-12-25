#include "PluginProcessor.h"
#include "PluginEditor.h"

GranularAudioProcessor::GranularAudioProcessor()
#if JucePlugin_IsSynth
    : juce::AudioProcessor(BusesProperties()
          .withOutput("Output", juce::AudioChannelSet::stereo(), true))
#else
    : juce::AudioProcessor(BusesProperties()
          .withInput("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true))
#endif
{
}

void GranularAudioProcessor::prepareToPlay(double, int)
{
}

void GranularAudioProcessor::releaseResources()
{
}

bool GranularAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto output = layouts.getMainOutputChannelSet();

    if (output != juce::AudioChannelSet::mono()
        && output != juce::AudioChannelSet::stereo())
        return false;

#if ! JucePlugin_IsSynth
    if (layouts.getMainInputChannelSet() != output)
        return false;
#endif

    return true;
}

void GranularAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

#if JucePlugin_IsSynth
    // The instrument is intentionally silent in this foundation build.
    // MIDI-triggered granular playback will be added in a later milestone.
    buffer.clear();
#else
    // The effect currently passes its input audio through unchanged.
    // Granular processing will replace this in a later milestone.
    juce::ignoreUnused(midiMessages);

    for (int channel = getTotalNumInputChannels();
         channel < getTotalNumOutputChannels();
         ++channel)
    {
        buffer.clear(channel, 0, buffer.getNumSamples());
    }
#endif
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
    return JucePlugin_WantsMidiInput;
}

bool GranularAudioProcessor::producesMidi() const
{
    return JucePlugin_ProducesMidiOutput;
}

bool GranularAudioProcessor::isMidiEffect() const
{
    return JucePlugin_IsMidiEffect;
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

void GranularAudioProcessor::getStateInformation(juce::MemoryBlock&)
{
}

void GranularAudioProcessor::setStateInformation(const void*, int)
{
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GranularAudioProcessor();
}
