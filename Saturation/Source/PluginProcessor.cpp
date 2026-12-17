#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout SaturationProcessor::createLayout() {
    juce::AudioProcessorValueTreeState::ParameterLayout l;
    l.add(std::make_unique<juce::AudioParameterFloat>("drive", "Drive", juce::NormalisableRange<float>(0.0f, 24.0f, 0.1f), 6.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("tone", "Tone", juce::NormalisableRange<float>(500.0f, 16000.0f, 10.0f, 0.35f), 5000.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("mix", "Mix", juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 100.0f));
    return l;
}
SaturationProcessor::SaturationProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true).withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "STATE", createLayout()) {}
void SaturationProcessor::prepareToPlay(double, int) {}
void SaturationProcessor::processBlock(juce::AudioBuffer<float>& b, juce::MidiBuffer&) {
    const float drive = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("drive")->load());
    const float mix = apvts.getRawParameterValue("mix")->load() * 0.01f;
    for (int i = 0; i < b.getNumSamples(); ++i)
        for (int c = 0; c < juce::jmin(b.getNumChannels(), 2); ++c) {
            const float dry = b.getSample(c, i);
            const float wet = std::tanh(dry * drive);
            b.setSample(c, i, wet * mix + dry * (1.0f - mix));
        }
}
juce::AudioProcessorEditor* SaturationProcessor::createEditor() { return new SaturationEditor(*this); }
void SaturationProcessor::getStateInformation(juce::MemoryBlock& d) { if (auto x = apvts.copyState().createXml()) copyXmlToBinary(*x, d); }
void SaturationProcessor::setStateInformation(const void* d, int s) { if (auto x = getXmlFromBinary(d, s)) if (x->hasTagName(apvts.state.getType())) apvts.replaceState(juce::ValueTree::fromXml(*x)); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new SaturationProcessor(); }
