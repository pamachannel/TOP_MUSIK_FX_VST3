#include "PluginProcessor.h"
#include "PluginEditor.h"

TopMusikFXAudioProcessor::TopMusikFXAudioProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout TopMusikFXAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    p.push_back (std::make_unique<juce::AudioParameterBool>  ("bypass",        "Bypass",          false));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("reverseOn",     "Reverse Active",  false));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("reverseMix",    "Reverse Mix",     0.0f, 1.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("reverseSlice",  "Reverse Slice s", 0.25f, 4.0f, 1.0f));

    p.push_back (std::make_unique<juce::AudioParameterBool>  ("brakeOn",       "Pause / Brake",   false));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("brakeTime",     "Brake Time ms",   80.0f, 2500.0f, 650.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("brakeCurve",    "Brake Curve",     0.6f, 2.5f, 1.6f));

    p.push_back (std::make_unique<juce::AudioParameterBool>  ("reverbOn",      "Reverb Active",   true));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("revSize",       "Reverb Size",     0.0f, 1.0f, 0.58f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("revDamping",    "Reverb Damping",  0.0f, 1.0f, 0.42f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("revPreDelay",   "Pre-Delay ms",    0.0f, 180.0f, 26.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("revMix",        "Reverb Mix",      0.0f, 1.0f, 0.28f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("outputDb",      "Output Gain dB", -12.0f, 6.0f, 0.0f));

    return { p.begin(), p.end() };
}

void TopMusikFXAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    ringSize = static_cast<int> (sampleRate * 6.0); // 6 seconds stereo lookback buffer
    ringBuffer.setSize (2, ringSize);
    ringBuffer.clear();
    writePos = 0;
    brakePhase = 0.0;

    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32> (samplesPerBlock), 2 };
    reverb.prepare (spec);
    preDelay.prepare (spec);
    preDelay.reset();
    revHighCut.prepare (spec);
    revHighCut.setType (juce::dsp::FirstOrderTPTFilterType::lowpass);
    revHighCut.setCutoffFrequency (8500.0f);
}

void TopMusikFXAudioProcessor::releaseResources()
{
    ringBuffer.clear();
}

bool TopMusikFXAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainOutputChannelSet() == layouts.getMainInputChannelSet();
}

void TopMusikFXAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int numChannels = juce::jmin (2, buffer.getNumChannels());
    const int numSamples = buffer.getNumSamples();

    if (*apvts.getRawParameterValue ("bypass") > 0.5f)
        return;

    const bool  reverseOn    = *apvts.getRawParameterValue ("reverseOn") > 0.5f;
    const float reverseMix   = *apvts.getRawParameterValue ("reverseMix");
    const float reverseSlice = *apvts.getRawParameterValue ("reverseSlice");

    const bool  brakeOn      = *apvts.getRawParameterValue ("brakeOn") > 0.5f;
    const float brakeTimeSec = *apvts.getRawParameterValue ("brakeTime") * 0.001f;
    const float brakeCurve   = *apvts.getRawParameterValue ("brakeCurve");

    const bool  reverbOn     = *apvts.getRawParameterValue ("reverbOn") > 0.5f;
    const float revSize      = *apvts.getRawParameterValue ("revSize");
    const float revDamping   = *apvts.getRawParameterValue ("revDamping");
    const float revPreMs     = *apvts.getRawParameterValue ("revPreDelay");
    const float revMix       = *apvts.getRawParameterValue ("revMix");
    const float outGain      = juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("outputDb")->load());

    const int sliceSamples = juce::jlimit (512, ringSize - 64, static_cast<int> (reverseSlice * currentSampleRate));
    const int fadeLen = juce::jmin (256, sliceSamples / 8);

    // 1. Reverse & Tape Brake / Pause stage
    for (int i = 0; i < numSamples; ++i)
    {
        for (int ch = 0; ch < numChannels; ++ch)
            ringBuffer.setSample (ch, writePos, buffer.getSample (ch, i));

        if (brakeOn)
        {
            if (!wasBrakeOn)
            {
                brakePhase = 0.0;
                brakeReadCursor = static_cast<double> (writePos);
                wasBrakeOn = true;
            }
            const double step = 1.0 / juce::jmax (1.0, brakeTimeSec * currentSampleRate);
            brakePhase = juce::jmin (1.0, brakePhase + step);
            const double rate = std::pow (1.0 - brakePhase, brakeCurve);
            const float env = brakePhase >= 0.999 ? 0.0f : static_cast<float> (brakePhase > 0.85 ? (1.0 - brakePhase) / 0.15 : 1.0);

            int idx0 = static_cast<int> (brakeReadCursor) % ringSize;
            if (idx0 < 0) idx0 += ringSize;
            int idx1 = (idx0 + 1) % ringSize;
            float frac = static_cast<float> (brakeReadCursor - std::floor (brakeReadCursor));

            for (int ch = 0; ch < numChannels; ++ch)
            {
                const float s0 = ringBuffer.getSample (ch, idx0);
                const float s1 = ringBuffer.getSample (ch, idx1);
                buffer.setSample (ch, i, (s0 + (s1 - s0) * frac) * env);
            }
            brakeReadCursor += rate;
            if (brakeReadCursor >= ringSize) brakeReadCursor -= ringSize;
        }
        else
        {
            wasBrakeOn = false;
            if (reverseOn)
            {
                if (!wasReverseOn)
                {
                    reverseReadOffset = 0;
                    wasReverseOn = true;
                }
                int rIdx = writePos - (reverseReadOffset * 2);
                while (rIdx < 0) rIdx += ringSize;
                rIdx %= ringSize;

                float win = 1.0f;
                if (reverseReadOffset < fadeLen) win = static_cast<float> (reverseReadOffset) / fadeLen;
                else if (reverseReadOffset > sliceSamples - fadeLen) win = static_cast<float> (sliceSamples - reverseReadOffset) / fadeLen;

                for (int ch = 0; ch < numChannels; ++ch)
                {
                    const float dry = buffer.getSample (ch, i);
                    const float wet = ringBuffer.getSample (ch, rIdx) * win;
                    buffer.setSample (ch, i, dry * (1.0f - reverseMix) + wet * reverseMix);
                }
                if (++reverseReadOffset >= sliceSamples) reverseReadOffset = 0;
            }
            else
            {
                wasReverseOn = false;
            }
        }

        if (++writePos >= ringSize) writePos = 0;
    }

    // 2. Studio Reverb stage with Pre-Delay & High-Cut Damping
    if (reverbOn && revMix > 0.001f)
    {
        juce::AudioBuffer<float> wetBuf;
        wetBuf.makeCopyOf (buffer);

        juce::dsp::AudioBlock<float> wetBlock (wetBuf);
        preDelay.setDelay (static_cast<float> (revPreMs * 0.001 * currentSampleRate));
        revHighCut.setCutoffFrequency (2200.0f + (1.0f - revDamping) * 9000.0f);

        juce::dsp::ProcessContextReplacing<float> wetCtx (wetBlock);
        preDelay.process (wetCtx);

        juce::dsp::Reverb::Parameters rp;
        rp.roomSize = revSize;
        rp.damping = revDamping;
        rp.wetLevel = 1.0f;
        rp.dryLevel = 0.0f;
        rp.width = 1.0f;
        reverb.setParameters (rp);
        reverb.process (wetCtx);
        revHighCut.process (wetCtx);

        const float dryGain = 1.0f - revMix * 0.55f;
        for (int ch = 0; ch < numChannels; ++ch)
        {
            buffer.applyGain (ch, 0, numSamples, dryGain);
            buffer.addFrom (ch, 0, wetBuf, ch, 0, numSamples, revMix);
        }
    }

    buffer.applyGain (outGain);
}

juce::AudioProcessorEditor* TopMusikFXAudioProcessor::createEditor()
{
    return new TopMusikFXAudioProcessorEditor (*this);
}

void TopMusikFXAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void TopMusikFXAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TopMusikFXAudioProcessor();
}
