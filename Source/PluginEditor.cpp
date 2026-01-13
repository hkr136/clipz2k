#include "PluginEditor.h"

using namespace CLIPZ2K;

//==============================================================================
// ★·.·´¯`·.·★ CONSTRUCTOR / DESTRUCTOR ★·.·´¯`·.·★
//==============================================================================

CLIPZ2KAudioProcessorEditor::CLIPZ2KAudioProcessorEditor(CLIPZ2KAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    // ═══════════ Setup Sliders ═══════════
    auto setupSlider = [this](juce::Slider& slider, juce::Label& label, 
                              const juce::String& name, const juce::String& suffix)
    {
        slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 18);
        slider.setColour(juce::Slider::rotarySliderFillColourId, Colours::sakuraPink);
        slider.setColour(juce::Slider::rotarySliderOutlineColourId, Colours::border);
        slider.setColour(juce::Slider::thumbColourId, Colours::sakuraPink);
        slider.setColour(juce::Slider::textBoxTextColourId, Colours::creamWhite);
        slider.setColour(juce::Slider::textBoxOutlineColourId, Colours::border);
        addAndMakeVisible(slider);
        
        label.setText(juce::String(CharPointer_UTF8("☆ ")) + name + juce::String(CharPointer_UTF8(" ☆")), 
                      juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centred);
        label.setColour(juce::Label::textColourId, Colours::lavender);
        label.setFont(juce::Font(11.0f));
        addAndMakeVisible(label);
    };
    
    setupSlider(driveSlider, driveLabel, "DRIVE", " dB");
    setupSlider(ceilingSlider, ceilingLabel, "CEILING", " dB");
    setupSlider(mixSlider, mixLabel, "MIX", "%");
    setupSlider(outputSlider, outputLabel, "OUTPUT", " dB");
    
    // ═══════════ Attachments ═══════════
    auto& apvts = audioProcessor.getAPVTS();
    driveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, ParamIDs::drive, driveSlider);
    ceilingAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, ParamIDs::ceiling, ceilingSlider);
    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, ParamIDs::mix, mixSlider);
    outputAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, ParamIDs::output, outputSlider);
    
    // ═══════════ Mode Buttons ═══════════
    auto modeNames = getClipModeNames();
    auto* modeParam = apvts.getParameter(ParamIDs::clipMode);
    int currentMode = static_cast<int>(modeParam->getValue() * (modeNames.size() - 1));
    
    for (int i = 0; i < 6; ++i)
    {
        modeButtons[i].setButtonText(modeNames[i]);
        modeButtons[i].setClickingTogglesState(true);
        modeButtons[i].setRadioGroupId(1001);
        modeButtons[i].setToggleState(i == currentMode, juce::dontSendNotification);
        
        modeButtons[i].setColour(juce::TextButton::buttonColourId, Colours::bgPanel);
        modeButtons[i].setColour(juce::TextButton::buttonOnColourId, Colours::sakuraPink.withAlpha(0.3f));
        modeButtons[i].setColour(juce::TextButton::textColourOffId, Colours::textMuted);
        modeButtons[i].setColour(juce::TextButton::textColourOnId, Colours::sakuraPink);
        
        modeButtons[i].onClick = [this, i, modeParam]()
        {
            modeParam->setValueNotifyingHost(static_cast<float>(i) / 5.0f);
            for (int j = 0; j < 6; ++j)
                modeButtons[j].setToggleState(j == i, juce::dontSendNotification);
        };
        
        addAndMakeVisible(modeButtons[i]);
    }
    
    // ═══════════ Oversample Buttons ═══════════
    auto oversampleNames = getOversampleNames();
    auto* oversampleParam = apvts.getParameter(ParamIDs::oversample);
    int currentOversample = static_cast<int>(oversampleParam->getValue() * 3);
    
    for (int i = 0; i < 4; ++i)
    {
        oversampleButtons[i].setButtonText(oversampleNames[i]);
        oversampleButtons[i].setClickingTogglesState(true);
        oversampleButtons[i].setRadioGroupId(1002);
        oversampleButtons[i].setToggleState(i == currentOversample, juce::dontSendNotification);
        
        oversampleButtons[i].setColour(juce::TextButton::buttonColourId, Colours::bgPanel);
        oversampleButtons[i].setColour(juce::TextButton::buttonOnColourId, Colours::skyBlue.withAlpha(0.3f));
        oversampleButtons[i].setColour(juce::TextButton::textColourOffId, Colours::textMuted);
        oversampleButtons[i].setColour(juce::TextButton::textColourOnId, Colours::skyBlue);
        
        oversampleButtons[i].onClick = [this, i, oversampleParam]()
        {
            oversampleParam->setValueNotifyingHost(static_cast<float>(i) / 3.0f);
            for (int j = 0; j < 4; ++j)
                oversampleButtons[j].setToggleState(j == i, juce::dontSendNotification);
        };
        
        addAndMakeVisible(oversampleButtons[i]);
    }
    
    // ═══════════ Window Setup ═══════════
    setSize(UI::windowWidth, UI::windowHeight);
    startTimerHz(30);  // 30 FPS for meters
}

CLIPZ2KAudioProcessorEditor::~CLIPZ2KAudioProcessorEditor()
{
    stopTimer();
}

//==============================================================================
// ★·.·´¯`·.·★ TIMER ★·.·´¯`·.·★
//==============================================================================

void CLIPZ2KAudioProcessorEditor::timerCallback()
{
    // Smooth metering
    float targetInput = audioProcessor.getInputLevel();
    float targetOutput = audioProcessor.getOutputLevel();
    
    currentInputLevel += (targetInput - currentInputLevel) * 0.3f;
    currentOutputLevel += (targetOutput - currentOutputLevel) * 0.3f;
    
    // Decay
    currentInputLevel *= 0.95f;
    currentOutputLevel *= 0.95f;
    
    repaint();
}

//==============================================================================
// ★·.·´¯`·.·★ PAINT ★·.·´¯`·.·★
//==============================================================================

void CLIPZ2KAudioProcessorEditor::paint(juce::Graphics& g)
{
    // Background
    g.fillAll(Colours::bgDark);
    
    auto bounds = getLocalBounds();
    
    // Header
    drawHeader(g, bounds.removeFromTop(50));
    
    // Meters section
    bounds.removeFromTop(5);
    drawMeters(g, bounds.removeFromTop(70));
    
    // Footer
    drawFooter(g, bounds.removeFromBottom(25));
}

//==============================================================================
// ★·.·´¯`·.·★ DRAW HEADER ★·.·´¯`·.·★
//==============================================================================

void CLIPZ2KAudioProcessorEditor::drawHeader(juce::Graphics& g, juce::Rectangle<int> bounds)
{
    g.setColour(Colours::sakuraPink);
    g.setFont(juce::Font(18.0f));
    
    juce::String title = juce::CharPointer_UTF8("★·.·´¯`·.·★ C L I P Z 2 K ★·.·´¯`·.·★");
    g.drawText(title, bounds, juce::Justification::centred);
    
    // Decorative line
    g.setColour(Colours::border);
    int y = bounds.getBottom() - 5;
    g.drawLine(20.0f, (float)y, (float)(bounds.getWidth() - 20), (float)y);
}

//==============================================================================
// ★·.·´¯`·.·★ DRAW METERS ★·.·´¯`·.·★
//==============================================================================

void CLIPZ2KAudioProcessorEditor::drawMeters(juce::Graphics& g, juce::Rectangle<int> bounds)
{
    bounds.reduce(UI::padding, 0);
    
    auto inputBounds = bounds.removeFromTop(30);
    auto outputBounds = bounds.removeFromTop(30);
    
    // Input meter
    drawAsciiBox(g, inputBounds, "INPUT");
    auto inputMeterArea = inputBounds.reduced(8, 6);
    g.setFont(juce::Font(juce::Font::getDefaultMonospacedFontName(), 12.0f, juce::Font::plain));
    
    juce::String inputMeter = getMeterString(currentInputLevel, 35);
    float inputDb = juce::Decibels::gainToDecibels(currentInputLevel, -60.0f);
    
    if (currentInputLevel > 0.95f)
        g.setColour(Colours::levelClip);
    else if (currentInputLevel > 0.7f)
        g.setColour(Colours::levelWarn);
    else
        g.setColour(Colours::levelOk);
    
    g.drawText(inputMeter, inputMeterArea.removeFromLeft(280), juce::Justification::left);
    g.setColour(Colours::creamWhite);
    g.drawText(juce::String(inputDb, 1) + "dB", inputMeterArea, juce::Justification::right);
    
    // Output meter
    drawAsciiBox(g, outputBounds, "OUTPUT");
    auto outputMeterArea = outputBounds.reduced(8, 6);
    
    juce::String outputMeter = getMeterString(currentOutputLevel, 35);
    float outputDb = juce::Decibels::gainToDecibels(currentOutputLevel, -60.0f);
    
    if (currentOutputLevel > 0.95f)
        g.setColour(Colours::levelClip);
    else if (currentOutputLevel > 0.7f)
        g.setColour(Colours::levelWarn);
    else
        g.setColour(Colours::levelOk);
    
    g.drawText(outputMeter, outputMeterArea.removeFromLeft(280), juce::Justification::left);
    g.setColour(Colours::creamWhite);
    g.drawText(juce::String(outputDb, 1) + "dB", outputMeterArea, juce::Justification::right);
}

//==============================================================================
// ★·.·´¯`·.·★ DRAW FOOTER ★·.·´¯`·.·★
//==============================================================================

void CLIPZ2KAudioProcessorEditor::drawFooter(juce::Graphics& g, juce::Rectangle<int> bounds)
{
    g.setColour(Colours::border);
    g.drawLine(20.0f, (float)bounds.getY(), (float)(bounds.getWidth() - 20), (float)bounds.getY());
    
    g.setColour(Colours::textMuted);
    g.setFont(10.0f);
    
    juce::String version = juce::CharPointer_UTF8("v1.0.0 ★ FREE ★ made with ♥");
    g.drawText(version, bounds.removeFromLeft(200).reduced(UI::padding, 0), juce::Justification::left);
    
    g.setColour(Colours::lavender);
    juce::String kaomoji = getKaomojiForLevel(currentOutputLevel);
    g.drawText(kaomoji, bounds.reduced(UI::padding, 0), juce::Justification::right);
}

//==============================================================================
// ★·.·´¯`·.·★ HELPERS ★·.·´¯`·.·★
//==============================================================================

void CLIPZ2KAudioProcessorEditor::drawAsciiBox(juce::Graphics& g, juce::Rectangle<int> bounds, 
                                                const juce::String& label)
{
    g.setColour(Colours::border);
    g.drawRect(bounds);
    
    if (label.isNotEmpty())
    {
        g.setColour(Colours::bgDark);
        auto labelWidth = g.getCurrentFont().getStringWidth(label) + 8;
        g.fillRect(bounds.getX() + 8, bounds.getY() - 1, labelWidth, 3);
        
        g.setColour(Colours::creamWhite);
        g.setFont(10.0f);
        g.drawText(juce::CharPointer_UTF8("─ ") + label + juce::CharPointer_UTF8(" ─"),
                   bounds.getX() + 4, bounds.getY() - 6, labelWidth + 10, 12,
                   juce::Justification::left);
    }
}

juce::String CLIPZ2KAudioProcessorEditor::getMeterString(float level, int width)
{
    int filledBlocks = static_cast<int>(level * width);
    juce::String meter;
    
    for (int i = 0; i < width; ++i)
    {
        if (i >= filledBlocks)
            meter += " ";
        else if (i < width * 0.5f)
            meter += juce::CharPointer_UTF8("░");
        else if (i < width * 0.75f)
            meter += juce::CharPointer_UTF8("▒");
        else if (i < width * 0.9f)
            meter += juce::CharPointer_UTF8("▓");
        else
            meter += juce::CharPointer_UTF8("█");
    }
    
    return meter;
}

juce::String CLIPZ2KAudioProcessorEditor::getKaomojiForLevel(float level)
{
    if (level > 0.95f)
        return juce::CharPointer_UTF8("(╯°□°)╯ CLIP!");
    else if (level > 0.8f)
        return juce::CharPointer_UTF8("(≧◡≦) ♪");
    else if (level > 0.5f)
        return juce::CharPointer_UTF8("(◕‿◕✿)");
    else if (level > 0.1f)
        return juce::CharPointer_UTF8("(￣ω￣)");
    else
        return juce::CharPointer_UTF8("(︶｡︶✽)");
}

//==============================================================================
// ★·.·´¯`·.·★ RESIZED ★·.·´¯`·.·★
//==============================================================================

void CLIPZ2KAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();
    
    // Skip header and meters
    bounds.removeFromTop(130);
    
    // Knobs section
    auto knobSection = bounds.removeFromTop(110);
    knobSection.reduce(UI::padding, 0);
    
    int knobWidth = knobSection.getWidth() / 4;
    
    auto setupKnobBounds = [&](juce::Slider& slider, juce::Label& label)
    {
        auto area = knobSection.removeFromLeft(knobWidth);
        label.setBounds(area.removeFromTop(16));
        slider.setBounds(area.reduced(5, 0));
    };
    
    setupKnobBounds(driveSlider, driveLabel);
    setupKnobBounds(ceilingSlider, ceilingLabel);
    setupKnobBounds(mixSlider, mixLabel);
    setupKnobBounds(outputSlider, outputLabel);
    
    // Mode buttons section
    bounds.removeFromTop(10);
    auto modeSection = bounds.removeFromTop(35);
    modeSection.reduce(UI::padding, 0);
    
    int modeButtonWidth = modeSection.getWidth() / 6;
    for (int i = 0; i < 6; ++i)
    {
        modeButtons[i].setBounds(modeSection.removeFromLeft(modeButtonWidth).reduced(2));
    }
    
    // Oversample buttons section
    bounds.removeFromTop(10);
    auto oversampleSection = bounds.removeFromTop(30);
    oversampleSection.reduce(UI::padding, 0);
    oversampleSection = oversampleSection.removeFromLeft(160);
    
    int oversampleButtonWidth = oversampleSection.getWidth() / 4;
    for (int i = 0; i < 4; ++i)
    {
        oversampleButtons[i].setBounds(oversampleSection.removeFromLeft(oversampleButtonWidth).reduced(2));
    }
}
