#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <array>
#include <vector>

class GranularAudioProcessor : public juce::AudioProcessor
{
public:
    GranularAudioProcessor();
    ~GranularAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destinationData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState parameters;

private:
    struct Grain
    {
        bool active = false;
        int age = 0;
        int length = 1;
        int startPosition = 0;
    };

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    static constexpr int maximumGrains = 32;
    static constexpr double captureBufferSeconds = 2.0;

    std::vector<std::vector<float>> captureBuffer;
    std::array<Grain, maximumGrains> grains {};
    juce::Random randomGenerator;
    int captureWritePosition = 0;
    int samplesUntilNextGrain = 0;
    int captureBufferLength = 0;
    int safetyDelaySamples = 0;
    double currentSampleRate = 44100.0;

    std::atomic<float>* grainSizeParameter = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GranularAudioProcessor)
};
