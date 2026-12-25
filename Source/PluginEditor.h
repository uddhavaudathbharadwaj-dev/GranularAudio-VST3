#pragma once

#include "PluginProcessor.h"
#include <array>

class CharacterPad : public juce::Component
{
public:
    CharacterPad();

    void paint(juce::Graphics&) override;
    void mouseDown(const juce::MouseEvent&) override;
    void mouseDrag(const juce::MouseEvent&) override;

private:
    void updatePosition(juce::Point<float>);

    float xPosition = 0.5f;
    float yPosition = 0.5f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CharacterPad)
};

class GranularAudioEditor : public juce::AudioProcessorEditor
{
public:
    explicit GranularAudioEditor(GranularAudioProcessor&);
    ~GranularAudioEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void setupKnob(juce::Slider&, juce::Label&, const juce::String&,
                   double, double, double);

    juce::Label titleLabel;
    juce::Label subtitleLabel;
    juce::Label controlsHeading;
    juce::Label grainHeading;
    juce::Label motionHeading;
    juce::Label outputHeading;

    juce::ComboBox presetSelector;
    juce::ComboBox motionSelector;

    std::array<juce::Slider, 7> knobs;
    std::array<juce::Label, 7> knobLabels;

    CharacterPad characterPad;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> grainSizeAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GranularAudioEditor)
};
