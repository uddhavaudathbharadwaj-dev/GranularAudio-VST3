#include "PluginEditor.h"

namespace
{
    const juce::Colour backgroundColour (0xff17191f);
    const juce::Colour panelColour      (0xff20232c);
    const juce::Colour borderColour     (0xff343946);
    const juce::Colour textColour       (0xfff1f2f5);
    const juce::Colour mutedColour      (0xff969dac);
    const juce::Colour pinkColour       (0xffff68b5);
    const juce::Colour blueColour       (0xff55aaff);
}

CharacterPad::CharacterPad()
{
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
}

void CharacterPad::paint(juce::Graphics& g)
{
    auto area = getLocalBounds().toFloat();
    auto pad = area.reduced(5.0f);

    g.setColour(panelColour);
    g.fillRoundedRectangle(pad, 14.0f);

    g.setColour(borderColour);
    g.drawRoundedRectangle(pad, 14.0f, 1.2f);

    auto inner = pad.reduced(24.0f);
    const float midX = inner.getCentreX();
    const float midY = inner.getCentreY();

    // Subtle grid.
    g.setColour(borderColour.withAlpha(0.65f));
    for (int i = 1; i < 4; ++i)
    {
        const float x = inner.getX() + inner.getWidth() * (float)i / 4.0f;
        const float y = inner.getY() + inner.getHeight() * (float)i / 4.0f;
        g.drawLine(x, inner.getY(), x, inner.getBottom(), 1.0f);
        g.drawLine(inner.getX(), y, inner.getRight(), y, 1.0f);
    }

    // X is pink; Y is blue.
    g.setColour(pinkColour.withAlpha(0.9f));
    g.drawLine(inner.getX(), midY, inner.getRight(), midY, 2.0f);
    g.setColour(blueColour.withAlpha(0.9f));
    g.drawLine(midX, inner.getY(), midX, inner.getBottom(), 2.0f);

    auto drawCorner = [&g](const juce::String& text, float x, float y,
                           juce::Justification justification)
    {
        g.setColour(mutedColour);
        g.setFont(juce::Font(13.0f, juce::Font::bold));
        g.drawText(text, juce::Rectangle<float>(x, y, 110.0f, 20.0f),
                   justification, false);
    };

    drawCorner("CRYSTAL", inner.getX(), inner.getY() - 22.0f,
               juce::Justification::left);
    drawCorner("FLUID", inner.getRight() - 110.0f, inner.getY() - 22.0f,
               juce::Justification::right);
    drawCorner("CHAOS", inner.getX(), inner.getBottom() + 5.0f,
               juce::Justification::left);
    drawCorner("PULSE", inner.getRight() - 110.0f, inner.getBottom() + 5.0f,
               juce::Justification::right);

    const juce::Point<float> marker(
        inner.getX() + xPosition * inner.getWidth(),
        inner.getBottom() - yPosition * inner.getHeight());

    g.setColour(juce::Colours::black.withAlpha(0.45f));
    g.fillEllipse(marker.x - 11.0f, marker.y - 11.0f, 22.0f, 22.0f);
    g.setColour(textColour);
    g.drawEllipse(marker.x - 10.0f, marker.y - 10.0f, 20.0f, 20.0f, 2.0f);
    g.setColour(pinkColour);
    g.fillEllipse(marker.x - 5.0f, marker.y - 5.0f, 10.0f, 10.0f);
}

void CharacterPad::mouseDown(const juce::MouseEvent& event)
{
    updatePosition(event.position);
}

void CharacterPad::mouseDrag(const juce::MouseEvent& event)
{
    updatePosition(event.position);
}

void CharacterPad::updatePosition(juce::Point<float> point)
{
    auto inner = getLocalBounds().toFloat().reduced(29.0f);
    if (inner.getWidth() <= 0.0f || inner.getHeight() <= 0.0f)
        return;

    xPosition = juce::jlimit(0.0f, 1.0f, (point.x - inner.getX()) / inner.getWidth());
    yPosition = juce::jlimit(0.0f, 1.0f, 1.0f - (point.y - inner.getY()) / inner.getHeight());
    repaint();
}

GranularAudioEditor::GranularAudioEditor(GranularAudioProcessor& processor)
    : juce::AudioProcessorEditor(&processor)
{
    titleLabel.setText("GRANULAR AUDIO", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(19.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, textColour);

    subtitleLabel.setText("GRANULAR SYNTHESIS", juce::dontSendNotification);
    subtitleLabel.setFont(juce::Font(10.0f, juce::Font::bold));
    subtitleLabel.setColour(juce::Label::textColourId, mutedColour);

    controlsHeading.setText("CONTROLS", juce::dontSendNotification);
    controlsHeading.setFont(juce::Font(11.0f, juce::Font::bold));
    controlsHeading.setColour(juce::Label::textColourId, mutedColour);

    auto setupHeading = [](juce::Label& label, const juce::String& text)
    {
        label.setText(text, juce::dontSendNotification);
        label.setFont(juce::Font(10.0f, juce::Font::bold));
        label.setColour(juce::Label::textColourId, mutedColour);
    };

    setupHeading(grainHeading, "GRAIN");
    setupHeading(motionHeading, "MOTION");
    setupHeading(outputHeading, "OUTPUT");

    modeSelector.addItem("EFFECT", 1);
    modeSelector.addItem("INSTRUMENT", 2);
    modeSelector.setSelectedId(1);
    modeSelector.setColour(juce::ComboBox::backgroundColourId, panelColour);
    modeSelector.setColour(juce::ComboBox::textColourId, textColour);
    modeSelector.setColour(juce::ComboBox::outlineColourId, borderColour);

    presetSelector.addItem("Default Preset", 1);
    presetSelector.setSelectedId(1);
    presetSelector.setColour(juce::ComboBox::backgroundColourId, panelColour);
    presetSelector.setColour(juce::ComboBox::textColourId, textColour);
    presetSelector.setColour(juce::ComboBox::outlineColourId, borderColour);

    motionSelector.addItem("Circular", 1);
    motionSelector.addItem("Horizontal", 2);
    motionSelector.addItem("Vertical", 3);
    motionSelector.addItem("Figure Eight", 4);
    motionSelector.addItem("Smooth Random", 5);
    motionSelector.setSelectedId(4);
    motionSelector.setColour(juce::ComboBox::backgroundColourId, panelColour);
    motionSelector.setColour(juce::ComboBox::textColourId, textColour);
    motionSelector.setColour(juce::ComboBox::outlineColourId, borderColour);

    setupKnob(knobs[0], knobLabels[0], "SIZE", 5.0, 500.0, 80.0);
    setupKnob(knobs[1], knobLabels[1], "DENSITY", 1.0, 100.0, 45.0);
    setupKnob(knobs[2], knobLabels[2], "PITCH", -24.0, 24.0, 0.0);
    setupKnob(knobs[3], knobLabels[3], "DEPTH", 0.0, 100.0, 35.0);
    setupKnob(knobs[4], knobLabels[4], "SPEED", 0.0, 100.0, 40.0);
    setupKnob(knobs[5], knobLabels[5], "WET / DRY", 0.0, 100.0, 70.0);
    setupKnob(knobs[6], knobLabels[6], "OUTPUT", 0.0, 100.0, 80.0);

    addAndMakeVisible(titleLabel);
    addAndMakeVisible(subtitleLabel);
    addAndMakeVisible(controlsHeading);
    addAndMakeVisible(grainHeading);
    addAndMakeVisible(motionHeading);
    addAndMakeVisible(outputHeading);
    addAndMakeVisible(modeSelector);
    addAndMakeVisible(presetSelector);
    addAndMakeVisible(motionSelector);
    addAndMakeVisible(characterPad);

    for (auto& knob : knobs)
        addAndMakeVisible(knob);
    for (auto& label : knobLabels)
        addAndMakeVisible(label);

    setSize(1100, 720);
    setResizable(true, true);
    setResizeLimits(850, 600, 1600, 1100);
}

void GranularAudioEditor::setupKnob(juce::Slider& slider, juce::Label& label,
                                    const juce::String& name,
                                    double minimum, double maximum, double initial)
{
    label.setText(name, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::Font(9.5f, juce::Font::bold));
    label.setColour(juce::Label::textColourId, mutedColour);

    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 58, 16);
    slider.setRange(minimum, maximum, 0.1);
    slider.setValue(initial, juce::dontSendNotification);
    slider.setColour(juce::Slider::rotarySliderFillColourId, pinkColour);
    slider.setColour(juce::Slider::rotarySliderOutlineColourId, borderColour);
    slider.setColour(juce::Slider::thumbColourId, textColour);
    slider.setColour(juce::Slider::textBoxTextColourId, textColour);
    slider.setColour(juce::Slider::textBoxBackgroundColourId, panelColour);
    slider.setColour(juce::Slider::textBoxOutlineColourId, borderColour);
}

void GranularAudioEditor::paint(juce::Graphics& g)
{
    g.fillAll(backgroundColour);

    g.setColour(panelColour);
    g.fillRoundedRectangle(12.0f, 66.0f, 250.0f,
                           (float)getHeight() - 78.0f, 12.0f);

    g.setColour(borderColour);
    g.drawLine(0.0f, 56.0f, (float)getWidth(), 56.0f, 1.0f);
    g.drawLine(274.0f, 68.0f, 274.0f, (float)getHeight() - 12.0f, 1.0f);

    g.setColour(mutedColour);
    g.setFont(juce::Font(10.0f));
    g.drawText("CHARACTER BLEND", 294, 66, getWidth() - 314, 18,
               juce::Justification::centredLeft);
}

void GranularAudioEditor::resized()
{
    auto bounds = getLocalBounds();

    titleLabel.setBounds(18, 8, 190, 25);
    subtitleLabel.setBounds(19, 31, 190, 16);
    modeSelector.setBounds(getWidth() - 330, 13, 125, 28);
    presetSelector.setBounds(getWidth() - 192, 13, 174, 28);

    const int leftX = 20;
    const int leftWidth = 234;
    controlsHeading.setBounds(leftX, 74, leftWidth, 20);

    const int knobWidth = 108;
    const int knobHeight = 104;
    const int col1 = leftX;
    const int col2 = leftX + 122;

    grainHeading.setBounds(leftX, 101, leftWidth, 16);
    const int grainY = 116;
    for (int i = 0; i < 3; ++i)
    {
        const int x = (i == 0) ? col1 : (i == 1 ? col2 : col1 + 61);
        const int y = grainY + (i == 2 ? 102 : 0);
        knobs[(size_t)i].setBounds(x, y + 13, knobWidth, 84);
        knobLabels[(size_t)i].setBounds(x, y, knobWidth, 16);
    }

    motionHeading.setBounds(leftX, 330, leftWidth, 16);
    knobs[3].setBounds(col1, 345, knobWidth, knobHeight - 15);
    knobLabels[3].setBounds(col1, 345, knobWidth, 16);
    knobs[4].setBounds(col2, 345, knobWidth, knobHeight - 15);
    knobLabels[4].setBounds(col2, 345, knobWidth, 16);
    motionSelector.setBounds(leftX + 4, 457, leftWidth - 8, 26);

    outputHeading.setBounds(leftX, 500, leftWidth, 16);
    knobs[5].setBounds(col1, 515, knobWidth, knobHeight - 15);
    knobLabels[5].setBounds(col1, 515, knobWidth, 16);
    knobs[6].setBounds(col2, 515, knobWidth, knobHeight - 15);
    knobLabels[6].setBounds(col2, 515, knobWidth, 16);

    auto rightArea = bounds.withTrimmedLeft(286).withTrimmedTop(88).reduced(12, 8);
    const int padSize = juce::jmax(200, juce::jmin(rightArea.getWidth(), rightArea.getHeight()));
    characterPad.setBounds(rightArea.getCentreX() - padSize / 2,
                           rightArea.getCentreY() - padSize / 2,
                           padSize, padSize);
}
