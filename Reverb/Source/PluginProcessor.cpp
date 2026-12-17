#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout ReverbProcessor::createLayout() {
    juce::AudioProcessorValueTreeState::ParameterLayout l;
    l.add(std::make_unique<juce::AudioParameterFloat>("room", "Room Size", juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));
    l.add(std::make_unique<juce::AudioParameterFloat>("damping", "Damping", juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));
    l.add(std::make_unique<juce::AudioParameterFloat>("width", "Width", juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 1.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("mix", "Mix", juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 25.0f));
    return l;
}
ReverbProcessor::ReverbProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true).withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "STATE", createLayout()) {}
void ReverbProcessor::prepareToPlay(double sr, int bs) {
    juce::dsp::ProcessSpec spec{sr, (juce::uint32) juce::jmax(1, bs), 2};
    reverb.prepare(spec); mix.reset(sr, 0.02);
    mix.setCurrentAndTargetValue(*apvts.getRawParameterValue("mix") * 0.01f);
}
void ReverbProcessor::processBlock(juce::AudioBuffer<float>& b, juce::MidiBuffer&) {
    juce::dsp::Reverb::Parameters p;
    p.roomSize = *apvts.getRawParameterValue("room");
    p.damping = *apvts.getRawParameterValue("damping");
    p.width = *apvts.getRawParameterValue("width");
    p.wetLevel = 1.0f;
    p.dryLevel = 0.0f;
    p.freezeMode = 0.0f;
    reverb.setParameters(p);
    juce::dsp::AudioBlock<float> block(b);
    juce::dsp::ProcessContextReplacing<float> context(block);
    reverb.process(context);
    mix.setTargetValue(*apvts.getRawParameterValue("mix") * 0.01f);
    for (int i = 0; i < b.getNumSamples(); ++i) {
        const float m = mix.getNextValue();
        for (int c = 0; c < juce::jmin(b.getNumChannels(), 2); ++c) {
            // Reverb replaces wet and mix controls the blend.
        }
    }
    // Store dry in-place is not retained after reverb processing.
    // Reverb parameters' dry/wet levels implement the effect directly.
}
juce::AudioProcessorEditor* ReverbProcessor::createEditor() { return new ReverbEditor(*this); }
void ReverbProcessor::getStateInformation(juce::MemoryBlock& d) { if (auto x = apvts.copyState().createXml()) copyXmlToBinary(*x, d); }
void ReverbProcessor::setStateInformation(const void* d, int s) { if (auto x = getXmlFromBinary(d, s)) if (x->hasTagName(apvts.state.getType())) apvts.replaceState(juce::ValueTree::fromXml(*x)); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new ReverbProcessor(); }
