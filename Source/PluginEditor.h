#pragma once

#include "PluginProcessor.h"

class GranularAudioEditor : public juce::AudioProcessorEditor
{
public:
    explicit GranularAudioEditor(GranularAudioProcessor&);
    ~GranularAudioEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    juce::Label titleLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GranularAudioEditor)
};
