#pragma once
#include "PluginProcessor.h"

class TopMusikFXAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit TopMusikFXAudioProcessorEditor (TopMusikFXAudioProcessor&);
    ~TopMusikFXAudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    TopMusikFXAudioProcessor& audioProcessor;

    juce::ToggleButton bypassBtn   { "Bypass" };
    juce::ToggleButton reverseBtn  { "REVERSE" };
    juce::ToggleButton brakeBtn    { "PAUSE / BRAKE" };
    juce::ToggleButton reverbBtn   { "REVERB" };

    juce::Slider revMixSlider, revSliceSlider;
    juce::Slider brakeTimeSlider, brakeCurveSlider;
    juce::Slider roomSizeSlider, dampingSlider, preDelaySlider, verbMixSlider, outputSlider;

    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;

    std::unique_ptr<ButtonAttachment> bypassAtt, reverseAtt, brakeAtt, reverbAtt;
    std::unique_ptr<SliderAttachment> revMixAtt, revSliceAtt, brakeTimeAtt, brakeCurveAtt;
    std::unique_ptr<SliderAttachment> roomSizeAtt, dampingAtt, preDelayAtt, verbMixAtt, outputAtt;

    void setupKnob (juce::Slider& s, const juce::String& suffix);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TopMusikFXAudioProcessorEditor)
};
