#include "PluginEditor.h"
EQEditor::EQEditor(EQProcessor& p):AudioProcessorEditor(&p),proc(p){
addControl("lowGain","Low Gain"," dB");addControl("lowFreq","Low Freq"," Hz");addControl("midGain","Mid Gain"," dB");
addControl("midFreq","Mid Freq"," Hz");addControl("highGain","High Gain"," dB");addControl("highFreq","High Freq"," Hz");setSize(620,230);}
void EQEditor::addControl(const juce::String&id,const juce::String&name,const juce::String&suffix){
auto*s=sliders.add(new juce::Slider);s->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);s->setTextBoxStyle(juce::Slider::TextBoxBelow,false,70,20);s->setTextValueSuffix(suffix);
attachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(proc.apvts,id,*s));auto*l=labels.add(new juce::Label);l->setText(name,juce::dontSendNotification);l->setJustificationType(juce::Justification::centred);addAndMakeVisible(*s);addAndMakeVisible(*l);}
void EQEditor::paint(juce::Graphics&g){g.fillAll(juce::Colour(0xff20242a));g.setColour(juce::Colours::white);g.setFont(21.0f);g.drawText("Jexy-Parametric-EQ",12,8,400,24,juce::Justification::left);}
void EQEditor::resized(){auto a=getLocalBounds().withTrimmedTop(40).reduced(10);int w=a.getWidth()/juce::jmax(1,sliders.size());for(int i=0;i<sliders.size();++i){auto c=a.removeFromLeft(w);labels[i]->setBounds(c.removeFromTop(20));sliders[i]->setBounds(c);}}
