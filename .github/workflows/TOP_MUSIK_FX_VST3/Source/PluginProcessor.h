#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class TopMusikFXAudioProcessor : public juce::AudioProcessor
{
public:
    TopMusikFXAudioProcessor();
    ~TopMusikFXAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    // Circular buffer for Reverse + Pause/Tape Brake
    juce::AudioBuffer<float> ringBuffer;
    int ringSize = 0;
    int writePos = 0;

    // Reverse state
    bool wasReverseOn = false;
    int reverseReadOffset = 0;

    // Tape Brake / Pause state
    double brakePhase = 0.0;       // 0..1 progress through slowdown
    double brakeReadCursor = 0.0;  // fractional read position inside ringBuffer
    bool wasBrakeOn = false;

    // Studio Reverb + Pre-delay + Damping
    juce::dsp::Reverb reverb;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> preDelay { 19200 };
    juce::dsp::FirstOrderTPTFilter<float> revHighCut;
    double currentSampleRate = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TopMusikFXAudioProcessor)
};
