#pragma once
#include "PluginProcessor.h"
#include <memory>
#include <vector>
class ReverbEditor : public juce::AudioProcessorEditor {
public:
 explicit ReverbEditor(ReverbProcessor&);
 void paint(juce::Graphics&) override;
 void resized() override;
private:
 ReverbProcessor& proc;
 juce::OwnedArray<juce::Slider> sliders;
 juce::OwnedArray<juce::Label> labels;
 std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> attachments;
 void addControl(const juce::String&,const juce::String&,const juce::String&);
};
