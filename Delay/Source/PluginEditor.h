#pragma once
#include "PluginProcessor.h"
#include <memory>
#include <vector>
class DelayEditor:public juce::AudioProcessorEditor{public:explicit DelayEditor(DelayProcessor&);void paint(juce::Graphics&)override;void resized()override;private:DelayProcessor&proc;juce::OwnedArray<juce::Slider>sliders;juce::OwnedArray<juce::Label>labels;std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>>attachments;};
