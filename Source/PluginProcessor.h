#pragma once

#include <JuceHeader.h>
#include "DSP/Clipper.h"
#include "Utils/Constants.h"

//==============================================================================
// ★·.·´¯`·.·★ CLIPZ2K AUDIO PROCESSOR ★·.·´¯`·.·★
//==============================================================================

class CLIPZ2KAudioProcessor : public juce::AudioProcessor
{
public:
    //==========================================================================
    CLIPZ2KAudioProcessor();
    ~CLIPZ2KAudioProcessor() override;

    //==========================================================================
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    //==========================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==========================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==========================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    //==========================================================================
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    //==========================================================================
    // Parameter access
    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    
    // Metering
    float getInputLevel() const  { return clipper.getInputLevel(); }
    float getOutputLevel() const { return clipper.getOutputLevel(); }

private:
    //==========================================================================
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void updateParameters();
    
    //==========================================================================
    juce::AudioProcessorValueTreeState apvts;
    CLIPZ2K::DSP::Clipper clipper;
    
    // Parameter pointers for real-time access
    std::atomic<float>* driveParam    = nullptr;
    std::atomic<float>* ceilingParam  = nullptr;
    std::atomic<float>* mixParam      = nullptr;
    std::atomic<float>* outputParam   = nullptr;
    std::atomic<float>* clipModeParam = nullptr;
    std::atomic<float>* oversampleParam = nullptr;

    //==========================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CLIPZ2KAudioProcessor)
};
