#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    constexpr float ratios[]   = { 2.0f, 4.0f, 10.0f };
    constexpr float attackMs[] = { 0.1f, 0.3f, 1.0f, 3.0f, 10.0f, 30.0f };
    constexpr float releaseS[] = { 0.1f, 0.3f, 0.6f, 1.2f };
    constexpr float kneeDb = 6.0f;
}

juce::AudioProcessorValueTreeState::ParameterLayout BusGlueProcessor::createLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout l;
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "threshold", 1 }, "Threshold",
                                                  NormalisableRange<float> (-30.0f, 10.0f, 0.1f), -10.0f));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "ratio", 1 }, "Ratio",
                                                   StringArray { "2:1", "4:1", "10:1" }, 1));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "attack", 1 }, "Attack",
                                                   StringArray { "0.1 ms", "0.3 ms", "1 ms", "3 ms", "10 ms", "30 ms" }, 2));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "release", 1 }, "Release",
                                                   StringArray { "0.1 s", "0.3 s", "0.6 s", "1.2 s", "Auto" }, 4));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "makeup", 1 }, "Makeup",
                                                  NormalisableRange<float> (0.0f, 20.0f, 0.1f), 0.0f));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "mix", 1 }, "Mix",
                                                  NormalisableRange<float> (0.0f, 100.0f, 1.0f), 100.0f));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "sidechainHpf", 1 }, "SC HPF",
                                                  NormalisableRange<float> (20.0f, 300.0f, 1.0f, 0.5f), 60.0f));
    return l;
}

BusGlueProcessor::BusGlueProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
}

bool BusGlueProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;
    return out == layouts.getMainInputChannelSet();
}

void BusGlueProcessor::prepareToPlay (double sr, int)
{
    sampleRate = sr;
    env = 0.0f;
    lastHpf = -1.0f;
    for (auto& f : sidechainHpf)
        f.reset();
    makeupSmoothed.reset (sr, 0.02);
    mixSmoothed.reset (sr, 0.02);
    makeupSmoothed.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("makeup")->load()));
    mixSmoothed.setCurrentAndTargetValue (apvts.getRawParameterValue ("mix")->load() * 0.01f);
}

void BusGlueProcessor::processBlock (juce::AudioBuffer<float>& buf, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int n   = buf.getNumSamples();
    const int nch = juce::jmin (buf.getNumChannels(), 2);
    for (int c = nch; c < buf.getNumChannels(); ++c)
        buf.clear (c, 0, n);

    const float thresh   = apvts.getRawParameterValue ("threshold")->load();
    const int   ratioIdx = (int) apvts.getRawParameterValue ("ratio")->load();
    const int   atkIdx   = (int) apvts.getRawParameterValue ("attack")->load();
    const int   relIdx   = (int) apvts.getRawParameterValue ("release")->load();
    const float hpfHz    = apvts.getRawParameterValue ("sidechainHpf")->load();

    makeupSmoothed.setTargetValue (juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("makeup")->load()));
    mixSmoothed.setTargetValue (apvts.getRawParameterValue ("mix")->load() * 0.01f);

    if (hpfHz != lastHpf)
    {
        lastHpf = hpfHz;
        for (auto& f : sidechainHpf)
            f.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighPass (sampleRate, hpfHz, 0.707f);
    }

    const float slope = 1.0f - 1.0f / ratios[juce::jlimit (0, 2, ratioIdx)];
    const float atkCoef = std::exp (-1.0f / (attackMs[juce::jlimit (0, 5, atkIdx)] * 0.001f * (float) sampleRate));

    float maxGr = 0.0f;

    for (int i = 0; i < n; ++i)
    {
        float dry[2] = { 0.0f, 0.0f };
        float peak = 0.0f;
        for (int c = 0; c < nch; ++c)
        {
            dry[c] = buf.getSample (c, i);
            peak = juce::jmax (peak, std::abs (sidechainHpf[(size_t) c].processSample (dry[c])));
        }

        // Gain computer with soft knee (dB domain)
        const float lvl  = juce::Decibels::gainToDecibels (peak, -100.0f);
        const float over = lvl - thresh;
        float gr = 0.0f;
        if (2.0f * over > -kneeDb)
        {
            if (2.0f * over < kneeDb)
            {
                const float t = over + kneeDb * 0.5f;
                gr = slope * t * t / (2.0f * kneeDb);
            }
            else
                gr = slope * over;
        }

        // Ballistics on the gain reduction
        if (gr > env)
        {
            env = atkCoef * env + (1.0f - atkCoef) * gr;
        }
        else
        {
            // Auto release adapts to the amount of gain reduction:
            // deeper reductions recover more slowly.
            const float relTime = relIdx >= 4
                ? juce::jmap (juce::jlimit (0.0f, 1.0f, env / 10.0f), 0.15f, 1.2f)
                : releaseS[juce::jlimit (0, 3, relIdx)];
            const float relCoef = std::exp (-1.0f / (relTime * (float) sampleRate));
            env = relCoef * env + (1.0f - relCoef) * gr;
        }
        maxGr = juce::jmax (maxGr, env);

        const float gain   = juce::Decibels::decibelsToGain (-env) * makeupSmoothed.getNextValue();
        const float mix    = mixSmoothed.getNextValue();

        for (int c = 0; c < nch; ++c)
        {
            // gentle console-style soft saturation on the processed path
            const float wet = std::tanh (dry[c] * gain * 1.1f) / 1.1f;
            buf.setSample (c, i, wet * mix + dry[c] * (1.0f - mix));
        }
    }

    gainReductionDb.store (maxGr);
}

const juce::String BusGlueProcessor::getName() const { return "Jexy-VCA-BusGlue"; }
juce::AudioProcessorEditor* BusGlueProcessor::createEditor() { return new BusGlueEditor (*this); }

void BusGlueProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, dest);
}

void BusGlueProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new BusGlueProcessor(); }
