#include "PluginEditor.h"

GranularAudioEditor::GranularAudioEditor(GranularAudioProcessor& processor)
    : juce::AudioProcessorEditor(&processor)
{
    titleLabel.setText("GRANULAR AUDIO", juce::dontSendNotification);
    titleLabel.setJustificationType(juce::Justification::centred);
    titleLabel.setFont(juce::Font(24.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, juce::Colours::white);

    addAndMakeVisible(titleLabel);
    setSize(520, 320);
}

void GranularAudioEditor::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colour(0xff17191f));

    graphics.setColour(juce::Colour(0xff292d38));
    graphics.drawRoundedRectangle(getLocalBounds().toFloat().reduced(12.0f), 12.0f, 1.0f);
}

void GranularAudioEditor::resized()
{
    titleLabel.setBounds(getLocalBounds().reduced(24));
}
