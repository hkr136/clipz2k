#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "Utils/Constants.h"

//==============================================================================
// ★·.·´¯`·.·★ CLIPZ2K EDITOR ★·.·´¯`·.·★
//==============================================================================

class CLIPZ2KAudioProcessorEditor : public juce::AudioProcessorEditor,
                                     public juce::Timer
{
public:
    explicit CLIPZ2KAudioProcessorEditor(CLIPZ2KAudioProcessor&);
    ~CLIPZ2KAudioProcessorEditor() override;

    //==========================================================================
    void paint(juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;

private:
    //==========================================================================
    // Drawing helpers
    void drawHeader(juce::Graphics& g, juce::Rectangle<int> bounds);
    void drawMeters(juce::Graphics& g, juce::Rectangle<int> bounds);
    void drawFooter(juce::Graphics& g, juce::Rectangle<int> bounds);
    void drawAsciiBox(juce::Graphics& g, juce::Rectangle<int> bounds, 
                      const juce::String& label = "");
    
    juce::String getMeterString(float level, int width);
    juce::String getKaomojiForLevel(float level);
    
    //==========================================================================
    CLIPZ2KAudioProcessor& audioProcessor;
    
    // Sliders (knobs)
    juce::Slider driveSlider;
    juce::Slider ceilingSlider;
    juce::Slider mixSlider;
    juce::Slider outputSlider;
    
    // Labels
    juce::Label driveLabel;
    juce::Label ceilingLabel;
    juce::Label mixLabel;
    juce::Label outputLabel;
    
    // Mode buttons
    std::array<juce::TextButton, 6> modeButtons;
    
    // Oversample buttons
    std::array<juce::TextButton, 4> oversampleButtons;
    
    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> driveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ceilingAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outputAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> modeAttachments[6];
    
    // Metering
    float currentInputLevel = 0.0f;
    float currentOutputLevel = 0.0f;
    
    //==========================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CLIPZ2KAudioProcessorEditor)
};
