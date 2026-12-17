#pragma once
#include "PluginProcessor.h"
#include <memory>
#include <vector>
class SaturationEditor:public juce::AudioProcessorEditor{
public:
 explicit SaturationEditor(SaturationProcessor&);
 void paint(juce::Graphics&)override;
 void resized()override;
private:
 SaturationProcessor&proc;
 juce::OwnedArray<juce::Slider>sliders;
 juce::OwnedArray<juce::Label>labels;
 std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>>attachments;
};
