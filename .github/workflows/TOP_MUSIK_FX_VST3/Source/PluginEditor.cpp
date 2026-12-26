#include "PluginEditor.h"

TopMusikFXAudioProcessorEditor::TopMusikFXAudioProcessorEditor (TopMusikFXAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (760, 400);

    const auto orange = juce::Colour (0xFFFF7900);
    for (auto* btn : { &bypassBtn, &reverseBtn, &brakeBtn, &reverbBtn })
    {
        btn->setColour (juce::ToggleButton::tickColourId, orange);
        addAndMakeVisible (*btn);
    }

    setupKnob (revMixSlider,    " %");
    setupKnob (revSliceSlider,  " s");
    setupKnob (brakeTimeSlider, " ms");
    setupKnob (brakeCurveSlider,"");
    setupKnob (roomSizeSlider,  "");
    setupKnob (dampingSlider,   "");
    setupKnob (preDelaySlider,  " ms");
    setupKnob (verbMixSlider,   " %");
    setupKnob (outputSlider,    " dB");

    auto& v = audioProcessor.apvts;
    bypassAtt    = std::make_unique<ButtonAttachment> (v, "bypass",       bypassBtn);
    reverseAtt   = std::make_unique<ButtonAttachment> (v, "reverseOn",    reverseBtn);
    brakeAtt     = std::make_unique<ButtonAttachment> (v, "brakeOn",      brakeBtn);
    reverbAtt    = std::make_unique<ButtonAttachment> (v, "reverbOn",     reverbBtn);
    revMixAtt    = std::make_unique<SliderAttachment> (v, "reverseMix",   revMixSlider);
    revSliceAtt  = std::make_unique<SliderAttachment> (v, "reverseSlice", revSliceSlider);
    brakeTimeAtt = std::make_unique<SliderAttachment> (v, "brakeTime",    brakeTimeSlider);
    brakeCurveAtt= std::make_unique<SliderAttachment> (v, "brakeCurve",   brakeCurveSlider);
    roomSizeAtt  = std::make_unique<SliderAttachment> (v, "revSize",      roomSizeSlider);
    dampingAtt   = std::make_unique<SliderAttachment> (v, "revDamping",   dampingSlider);
    preDelayAtt  = std::make_unique<SliderAttachment> (v, "revPreDelay",  preDelaySlider);
    verbMixAtt   = std::make_unique<SliderAttachment> (v, "revMix",       verbMixSlider);
    outputAtt    = std::make_unique<SliderAttachment> (v, "outputDb",     outputSlider);
}

void TopMusikFXAudioProcessorEditor::setupKnob (juce::Slider& s, const juce::String& suffix)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 20);
    s.setTextValueSuffix (suffix);
    s.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xFFFF7900));
    s.setColour (juce::Slider::thumbColourId, juce::Colours::white);
    addAndMakeVisible (s);
}

void TopMusikFXAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xFF171719));

    // Top Orange Accent Header Bar
    g.setColour (juce::Colour (0xFF222226));
    g.fillRect (0, 0, getWidth(), 56);
    g.setColour (juce::Colour (0xFFFF7900));
    g.fillRect (0, 54, getWidth(), 2);

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (20.0f).withStyle ("Bold"));
    g.drawText ("TOP MUSIK FX", 24, 14, 240, 28, juce::Justification::centredLeft);
    g.setColour (juce::Colour (0xFFFF9D3B));
    g.setFont (juce::FontOptions (12.0f));
    g.drawText ("REVERSE  ·  PAUSE / BRAKE  ·  REVERB  (VST3 / AU)", 180, 18, 380, 20, juce::Justification::centredLeft);

    // 3 Module Frames
    g.setColour (juce::Colour (0xFF202026));
    g.fillRoundedRectangle (20.0f, 76.0f, 220.0f, 250.0f, 10.0f);
    g.fillRoundedRectangle (254.0f, 76.0f, 220.0f, 250.0f, 10.0f);
    g.fillRoundedRectangle (488.0f, 76.0f, 252.0f, 250.0f, 10.0f);
}

void TopMusikFXAudioProcessorEditor::resized()
{
    bypassBtn.setBounds (640, 16, 100, 24);

    reverseBtn.setBounds (34, 88, 180, 26);
    revMixSlider.setBounds (36, 130, 88, 105);
    revSliceSlider.setBounds (134, 130, 88, 105);

    brakeBtn.setBounds (268, 88, 180, 26);
    brakeTimeSlider.setBounds (270, 130, 88, 105);
    brakeCurveSlider.setBounds (368, 130, 88, 105);

    reverbBtn.setBounds (502, 88, 180, 26);
    roomSizeSlider.setBounds (500, 125, 76, 92);
    dampingSlider.setBounds (580, 125, 76, 92);
    preDelaySlider.setBounds (656, 125, 76, 92);
    verbMixSlider.setBounds (540, 224, 82, 92);

    outputSlider.setBounds (325, 336, 110, 56);
}
