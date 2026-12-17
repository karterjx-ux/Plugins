#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout EQProcessor::createLayout() {
    juce::AudioProcessorValueTreeState::ParameterLayout l;
    l.add(std::make_unique<juce::AudioParameterFloat>("lowGain", "Low Gain", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("lowFreq", "Low Frequency", juce::NormalisableRange<float>(20.0f, 1000.0f, 1.0f, 0.35f), 100.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("midGain", "Mid Gain", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("midFreq", "Mid Frequency", juce::NormalisableRange<float>(200.0f, 8000.0f, 1.0f, 0.35f), 1000.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("highGain", "High Gain", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    l.add(std::make_unique<juce::AudioParameterFloat>("highFreq", "High Frequency", juce::NormalisableRange<float>(1000.0f, 16000.0f, 1.0f, 0.35f), 8000.0f));
    return l;
}
EQProcessor::EQProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true).withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "STATE", createLayout()) {}
void EQProcessor::prepareToPlay(double sr, int) {
    sampleRate = sr;
}
void EQProcessor::processBlock(juce::AudioBuffer<float>& b, juce::MidiBuffer&) {
    const float lowFreq = apvts.getRawParameterValue("lowFreq")->load();
    const float midFreq = apvts.getRawParameterValue("midFreq")->load();
    const float highFreq = apvts.getRawParameterValue("highFreq")->load();
    for (int c = 0; c < juce::jmin(b.getNumChannels(), 2); ++c) {
        lowFilter[(size_t) c].coefficients =
            juce::dsp::IIR::Coefficients<float>::makeLowShelf(sampleRate, lowFreq, 0.707f,
                juce::Decibels::decibelsToGain(apvts.getRawParameterValue("lowGain")->load()));
        midFilter[(size_t) c].coefficients =
            juce::dsp::IIR::Coefficients<float>::makePeakFilter(sampleRate, midFreq, 1.0f,
                juce::Decibels::decibelsToGain(apvts.getRawParameterValue("midGain")->load()));
        highFilter[(size_t) c].coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighShelf(sampleRate, highFreq, 0.707f,
                juce::Decibels::decibelsToGain(apvts.getRawParameterValue("highGain")->load()));
        for (int i = 0; i < b.getNumSamples(); ++i) {
            float s = b.getSample(c, i);
            s = lowFilter[(size_t) c].processSample(s);
            s = midFilter[(size_t) c].processSample(s);
            b.setSample(c, i, highFilter[(size_t) c].processSample(s));
        }
    }
}
juce::AudioProcessorEditor* EQProcessor::createEditor() { return new EQEditor(*this); }
void EQProcessor::getStateInformation(juce::MemoryBlock& d) { if (auto x = apvts.copyState().createXml()) copyXmlToBinary(*x, d); }
void EQProcessor::setStateInformation(const void* d, int s) { if (auto x = getXmlFromBinary(d, s)) if (x->hasTagName(apvts.state.getType())) apvts.replaceState(juce::ValueTree::fromXml(*x)); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new EQProcessor(); }
