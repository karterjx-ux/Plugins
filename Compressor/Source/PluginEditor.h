#pragma once
#include "PluginProcessor.h"
#include <memory>
#include <vector>
class CompressorEditor : public juce::AudioProcessorEditor {
public:
    explicit CompressorEditor(CompressorProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    CompressorProcessor& proc;
    juce::OwnedArray<juce::Slider> sliders;
    juce::OwnedArray<juce::Label> labels;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> attachments;
    void addControl(const juce::String&, const juce::String&, const juce::String&);
};
