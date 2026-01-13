#pragma once

#include <JuceHeader.h>
#include "ClipperModes.h"
#include "../Utils/Constants.h"

namespace CLIPZ2K {
namespace DSP {

//==============================================================================
// ★·.·´¯`·.·★ CLIPPER PROCESSOR ★·.·´¯`·.·★
//==============================================================================

class Clipper
{
public:
    Clipper() = default;
    ~Clipper() = default;
    
    //==========================================================================
    void prepare(double sampleRate, int samplesPerBlock)
    {
        this->sampleRate = sampleRate;
        
        // Инициализация oversampling (до 8x)
        for (int i = 0; i < 4; ++i)
        {
            oversamplers[i] = std::make_unique<juce::dsp::Oversampling<float>>(
                2,  // channels
                i,  // order: 0=1x, 1=2x, 2=4x, 3=8x
                juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR,
                true  // isMaximumQuality
            );
            oversamplers[i]->initProcessing(static_cast<size_t>(samplesPerBlock));
        }
        
        currentOversampleIndex = 2;  // Default 4x
    }
    
    //==========================================================================
    void process(juce::AudioBuffer<float>& buffer)
    {
        auto* oversampler = oversamplers[currentOversampleIndex].get();
        if (oversampler == nullptr)
            return;
        
        juce::dsp::AudioBlock<float> block(buffer);
        
        // Применяем входное усиление (drive)
        float driveLinear = juce::Decibels::decibelsToGain(driveDb);
        block.multiplyBy(driveLinear);
        
        // Сохраняем dry сигнал для mix
        juce::AudioBuffer<float> dryBuffer;
        if (mixAmount < 1.0f)
        {
            dryBuffer.makeCopyOf(buffer);
        }
        
        // Oversampling up
        auto oversampledBlock = oversampler->processSamplesUp(block);
        
        // Применяем клиппинг
        float ceilingLinear = juce::Decibels::decibelsToGain(ceilingDb);
        float effectiveDrive = driveLinear / ceilingLinear;  // Нормализуем drive относительно ceiling
        
        for (size_t channel = 0; channel < oversampledBlock.getNumChannels(); ++channel)
        {
            auto* channelData = oversampledBlock.getChannelPointer(channel);
            for (size_t i = 0; i < oversampledBlock.getNumSamples(); ++i)
            {
                channelData[i] = processClip(channelData[i], clipMode, effectiveDrive, ceilingLinear);
            }
        }
        
        // Oversampling down
        oversampler->processSamplesDown(block);
        
        // Применяем выходное усиление
        float outputLinear = juce::Decibels::decibelsToGain(outputDb);
        block.multiplyBy(outputLinear);
        
        // Mix dry/wet
        if (mixAmount < 1.0f)
        {
            for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
            {
                auto* wet = buffer.getWritePointer(channel);
                const auto* dry = dryBuffer.getReadPointer(channel);
                
                for (int i = 0; i < buffer.getNumSamples(); ++i)
                {
                    wet[i] = dry[i] * (1.0f - mixAmount) + wet[i] * mixAmount;
                }
            }
        }
        
        // Обновляем уровни для метров
        updateLevels(buffer);
    }
    
    //==========================================================================
    // Setters
    void setDrive(float db)      { driveDb = db; }
    void setCeiling(float db)    { ceilingDb = db; }
    void setMix(float percent)   { mixAmount = percent / 100.0f; }
    void setOutput(float db)     { outputDb = db; }
    void setClipMode(int mode)   { clipMode = static_cast<ClipMode>(mode); }
    
    void setOversampleIndex(int index)
    {
        currentOversampleIndex = juce::jlimit(0, 3, index);
    }
    
    //==========================================================================
    // Getters для метров
    float getInputLevel() const  { return inputLevel.load(); }
    float getOutputLevel() const { return outputLevel.load(); }
    
    // Латентность
    float getLatencySamples() const
    {
        if (oversamplers[currentOversampleIndex] != nullptr)
            return oversamplers[currentOversampleIndex]->getLatencyInSamples();
        return 0.0f;
    }
    
private:
    //==========================================================================
    void updateLevels(const juce::AudioBuffer<float>& buffer)
    {
        float maxLevel = 0.0f;
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        {
            auto level = buffer.getMagnitude(channel, 0, buffer.getNumSamples());
            maxLevel = std::max(maxLevel, level);
        }
        outputLevel.store(maxLevel);
    }
    
    //==========================================================================
    double sampleRate = 44100.0;
    
    // Parameters
    float driveDb   = ParamDefaults::drive;
    float ceilingDb = ParamDefaults::ceiling;
    float mixAmount = ParamDefaults::mix / 100.0f;
    float outputDb  = ParamDefaults::output;
    ClipMode clipMode = static_cast<ClipMode>(ParamDefaults::clipMode);
    
    // Oversampling
    std::unique_ptr<juce::dsp::Oversampling<float>> oversamplers[4];
    int currentOversampleIndex = 2;  // 4x by default
    
    // Metering
    std::atomic<float> inputLevel  { 0.0f };
    std::atomic<float> outputLevel { 0.0f };
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Clipper)
};

} // namespace DSP
} // namespace CLIPZ2K
