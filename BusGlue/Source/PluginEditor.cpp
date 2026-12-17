#include "PluginEditor.h"

BusGlueEditor::BusGlueEditor (BusGlueProcessor& p) : AudioProcessorEditor (&p), proc (p)
{
    addKnob ("threshold",    "Threshold", " dB", false);
    addKnob ("ratio",        "Ratio",     "",    true);
    addKnob ("attack",       "Attack",    "",    true);
    addKnob ("release",      "Release",   "",    true);
    addKnob ("makeup",       "Makeup",    " dB", false);
    addKnob ("mix",          "Mix",       " %",  false);
    addKnob ("sidechainHpf", "SC HPF",    " Hz", false);

    setSize (640, 260);
    startTimerHz (30);
}

void BusGlueEditor::addKnob (const juce::String& id, const juce::String& name, const juce::String& suffix, bool isChoice)
{
    auto k = std::make_unique<Knob>();
    k->slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    k->slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 20);
    k->slider.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffe0a030));
    k->label.setText (name, juce::dontSendNotification);
    k->label.setJustificationType (juce::Justification::centred);
    k->label.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (k->slider);
    addAndMakeVisible (k->label);
    k->attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, id, k->slider);

    if (isChoice)
    {
        auto* param = proc.apvts.getParameter (id);
        k->slider.textFromValueFunction = [param] (double v)
        {
            return param->getText (param->convertTo0to1 ((float) v), 20);
        };
        k->slider.updateText();
    }
    else
        k->slider.setTextValueSuffix (suffix);

    knobs.push_back (std::move (k));
}

void BusGlueEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff22262b));
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (20.0f, juce::Font::bold));
    g.drawText ("BusGlue", 12, 8, 200, 26, juce::Justification::left);

    // gain reduction meter (right-to-left bar, 0 to 20 dB)
    auto meter = juce::Rectangle<float> (440.0f, 14.0f, 190.0f, 14.0f);
    g.setColour (juce::Colour (0xff111316));
    g.fillRect (meter);
    const float w = meter.getWidth() * juce::jlimit (0.0f, 1.0f, meterValue / 20.0f);
    g.setColour (juce::Colour (0xffe0a030));
    g.fillRect (meter.removeFromRight (w));
    g.setColour (juce::Colours::lightgrey);
    g.setFont (juce::FontOptions (12.0f));
    g.drawText ("GR " + juce::String (meterValue, 1) + " dB", 330, 12, 104, 18, juce::Justification::right);
}

void BusGlueEditor::resized()
{
    auto area = getLocalBounds().withTrimmedTop (44).reduced (10, 6);
    const int w = area.getWidth() / (int) knobs.size();
    for (auto& k : knobs)
    {
        auto col = area.removeFromLeft (w);
        k->label.setBounds (col.removeFromTop (20));
        k->slider.setBounds (col);
    }
}

void BusGlueEditor::timerCallback()
{
    const float target = proc.gainReductionDb.load();
    meterValue += (target - meterValue) * 0.4f;
    repaint (320, 8, 320, 26);
}
