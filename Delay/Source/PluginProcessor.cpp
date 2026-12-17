#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout DelayProcessor::createLayout() {
    juce::AudioProcessorValueTreeState::ParameterLayout l;
    l.add(std::make_unique<juce::AudioParameterFloat>("time", "Time", juce::NormalisableRange<float>(1.0f, 2000.0f, 1.0f, 0.35f), 300.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("feedback", "Feedback", juce::NormalisableRange<float>(0.0f, 95.0f, 0.1f), 35.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("mix", "Mix", juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 30.0f));
    return l;
}
DelayProcessor::DelayProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true).withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "STATE", createLayout()) {}
void DelayProcessor::prepareToPlay(double sr, int) {
    delayL.prepare({ sr, 512, 2 }); delayR.prepare({ sr, 512, 2 });
    delayL.reset(); delayR.reset();
}
void DelayProcessor::processBlock(juce::AudioBuffer<float>& b, juce::MidiBuffer&) {
    const float timeMs = apvts.getRawParameterValue("time")->load();
    const float feedback = apvts.getRawParameterValue("feedback")->load() * 0.01f;
    const float mix = apvts.getRawParameterValue("mix")->load() * 0.01f;
    delayL.setDelay(timeMs * 0.001f * (float) getSampleRate());
    delayR.setDelay(timeMs * 0.001f * (float) getSampleRate());
    for (int i = 0; i < b.getNumSamples(); ++i) {
        for (int c = 0; c < juce::jmin(b.getNumChannels(), 2); ++c) {
            const float dry = b.getSample(c, i);
            auto& line = c == 0 ? delayL : delayR;
            const float delayed = line.popSample(0);
            line.pushSample(0, dry + delayed * feedback);
            b.setSample(c, i, dry * (1.0f - mix) + delayed * mix);
        }
    }
}
juce::AudioProcessorEditor* DelayProcessor::createEditor() { return new DelayEditor(*this); }
void DelayProcessor::getStateInformation(juce::MemoryBlock& d) { if (auto x = apvts.copyState().createXml()) copyXmlToBinary(*x, d); }
void DelayProcessor::setStateInformation(const void* d, int s) { if (auto x = getXmlFromBinary(d, s)) if (x->hasTagName(apvts.state.getType())) apvts.replaceState(juce::ValueTree::fromXml(*x)); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new DelayProcessor(); }
