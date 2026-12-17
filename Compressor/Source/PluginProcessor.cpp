#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout CompressorProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout l;
    l.add(std::make_unique<juce::AudioParameterFloat>("threshold", "Threshold", juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f), -18.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("ratio", "Ratio", juce::NormalisableRange<float>(1.0f, 20.0f, 0.1f), 4.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("attack", "Attack", juce::NormalisableRange<float>(0.1f, 100.0f, 0.1f, 0.4f), 10.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("release", "Release", juce::NormalisableRange<float>(10.0f, 1000.0f, 1.0f, 0.35f), 120.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("makeup", "Makeup", juce::NormalisableRange<float>(0.0f, 24.0f, 0.1f), 0.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("mix", "Mix", juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 100.0f));
    return l;
}
CompressorProcessor::CompressorProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true).withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "STATE", createLayout()) {}

void CompressorProcessor::prepareToPlay(double sr, int) {
    sampleRate = sr;
    env = 0.0f;
    makeup.reset(sr, 0.02); mix.reset(sr, 0.02);
    makeup.setCurrentAndTargetValue(1.0f); mix.setCurrentAndTargetValue(1.0f);
}
void CompressorProcessor::processBlock(juce::AudioBuffer<float>& b, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;
    const int n = b.getNumSamples(), channels = juce::jmin(b.getNumChannels(), 2);
    const float threshold = apvts.getRawParameterValue("threshold")->load();
    const float ratio = juce::jlimit(1.0f, 20.0f, apvts.getRawParameterValue("ratio")->load());
    const float attack = apvts.getRawParameterValue("attack")->load() * 0.001f;
    const float release = apvts.getRawParameterValue("release")->load() * 0.001f;
    const float makeupDb = apvts.getRawParameterValue("makeup")->load();
    makeup.setTargetValue(juce::Decibels::decibelsToGain(makeupDb));
    mix.setTargetValue(apvts.getRawParameterValue("mix")->load() * 0.01f);
    const float attackCoef = std::exp(-1.0f / (attack * (float) sampleRate));
    const float releaseCoef = std::exp(-1.0f / (release * (float) sampleRate));
    for (int i = 0; i < n; ++i) {
        float peak = 0.0f;
        for (int c = 0; c < channels; ++c) peak = juce::jmax(peak, std::abs(b.getSample(c, i)));
        const float levelDb = juce::Decibels::gainToDecibels(peak, -100.0f);
        const float over = levelDb - threshold;
        float gr = over > 0.0f ? over - over / ratio : 0.0f;
        env = gr > env ? attackCoef * env + (1.0f - attackCoef) * gr : releaseCoef * env + (1.0f - releaseCoef) * gr;
        const float gain = juce::Decibels::decibelsToGain(-env) * makeup.getNextValue();
        const float wetMix = mix.getNextValue();
        for (int c = 0; c < channels; ++c) {
            const float dry = b.getSample(c, i);
            b.setSample(c, i, dry * gain * wetMix + dry * (1.0f - wetMix));
        }
    }
}
juce::AudioProcessorEditor* CompressorProcessor::createEditor() { return new CompressorEditor(*this); }
void CompressorProcessor::getStateInformation(juce::MemoryBlock& d) { if (auto x = apvts.copyState().createXml()) copyXmlToBinary(*x, d); }
void CompressorProcessor::setStateInformation(const void* d, int s) { if (auto x = getXmlFromBinary(d, s)) if (x->hasTagName(apvts.state.getType())) apvts.replaceState(juce::ValueTree::fromXml(*x)); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new CompressorProcessor(); }
