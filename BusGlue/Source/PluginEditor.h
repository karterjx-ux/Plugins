#pragma once
#include "PluginProcessor.h"
#include <memory>
#include <vector>

class BusGlueEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit BusGlueEditor (BusGlueProcessor&);
    ~BusGlueEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct Knob
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    void addKnob (const juce::String& id, const juce::String& name, const juce::String& suffix, bool isChoice);
    void timerCallback() override;

    BusGlueProcessor& proc;
    std::vector<std::unique_ptr<Knob>> knobs;
    float meterValue = 0.0f;
};
