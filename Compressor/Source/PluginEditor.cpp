#include "PluginEditor.h"
CompressorEditor::CompressorEditor(CompressorProcessor& p) : AudioProcessorEditor(&p), proc(p) {
    addControl("threshold","Threshold"," dB"); addControl("ratio","Ratio"," :1");
    addControl("attack","Attack"," ms"); addControl("release","Release"," ms");
    addControl("makeup","Makeup"," dB"); addControl("mix","Mix"," %");
    setSize(620, 230);
}
void CompressorEditor::addControl(const juce::String& id,const juce::String& name,const juce::String& suffix) {
    auto* s=sliders.add(new juce::Slider); s->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s->setTextBoxStyle(juce::Slider::TextBoxBelow,false,70,20); s->setTextValueSuffix(suffix);
    attachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(proc.apvts,id,*s));
    auto* l=labels.add(new juce::Label); l->setText(name,juce::dontSendNotification); l->setJustificationType(juce::Justification::centred);
    addAndMakeVisible(*s); addAndMakeVisible(*l);
}
void CompressorEditor::paint(juce::Graphics& g) { g.fillAll(juce::Colour(0xff20242a)); g.setColour(juce::Colours::white); g.setFont(21.0f); g.drawText("Jexy-FET-Compressor",12,8,400,24,juce::Justification::left); }
void CompressorEditor::resized() {
    auto a=getLocalBounds().withTrimmedTop(40).reduced(10);
    int w=a.getWidth()/juce::jmax(1,sliders.size());
    for(int i=0;i<sliders.size();++i){auto c=a.removeFromLeft(w);labels[i]->setBounds(c.removeFromTop(20));sliders[i]->setBounds(c);}
}
