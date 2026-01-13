#include "PluginProcessor.h"
#include "PluginEditor.h"

using namespace CLIPZ2K;

//==============================================================================
// ★·.·´¯`·.·★ CONSTRUCTOR / DESTRUCTOR ★·.·´¯`·.·★
//==============================================================================

CLIPZ2KAudioProcessor::CLIPZ2KAudioProcessor()
    : AudioProcessor(BusesProperties()
                     .withInput("Input", juce::AudioChannelSet::stereo(), true)
                     .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "CLIPZ2K_PARAMS", createParameterLayout())
{
    // Get raw parameter pointers for real-time access
    driveParam     = apvts.getRawParameterValue(ParamIDs::drive);
    ceilingParam   = apvts.getRawParameterValue(ParamIDs::ceiling);
    mixParam       = apvts.getRawParameterValue(ParamIDs::mix);
    outputParam    = apvts.getRawParameterValue(ParamIDs::output);
    clipModeParam  = apvts.getRawParameterValue(ParamIDs::clipMode);
    oversampleParam = apvts.getRawParameterValue(ParamIDs::oversample);
}

CLIPZ2KAudioProcessor::~CLIPZ2KAudioProcessor()
{
}

//==============================================================================
// ★·.·´¯`·.·★ PARAMETER LAYOUT ★·.·´¯`·.·★
//==============================================================================

juce::AudioProcessorValueTreeState::ParameterLayout CLIPZ2KAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    
    // Drive: 0 to 48 dB
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::drive, 1 },
        "Drive",
        juce::NormalisableRange<float>(ParamRanges::driveMin, ParamRanges::driveMax, 0.1f, 0.5f),
        ParamDefaults::drive,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float v, int) { return juce::String(v, 1) + " dB"; },
        nullptr
    ));
    
    // Ceiling: -12 to 0 dB
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::ceiling, 1 },
        "Ceiling",
        juce::NormalisableRange<float>(ParamRanges::ceilingMin, ParamRanges::ceilingMax, 0.1f),
        ParamDefaults::ceiling,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float v, int) { return juce::String(v, 1) + " dB"; },
        nullptr
    ));
    
    // Mix: 0 to 100%
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::mix, 1 },
        "Mix",
        juce::NormalisableRange<float>(ParamRanges::mixMin, ParamRanges::mixMax, 1.0f),
        ParamDefaults::mix,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float v, int) { return juce::String(static_cast<int>(v)) + "%"; },
        nullptr
    ));
    
    // Output: -24 to +12 dB
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::output, 1 },
        "Output",
        juce::NormalisableRange<float>(ParamRanges::outputMin, ParamRanges::outputMax, 0.1f),
        ParamDefaults::output,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float v, int) { return juce::String(v, 1) + " dB"; },
        nullptr
    ));
    
    // Clip Mode
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { ParamIDs::clipMode, 1 },
        "Clip Mode",
        getClipModeNames(),
        ParamDefaults::clipMode
    ));
    
    // Oversampling
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { ParamIDs::oversample, 1 },
        "Oversampling",
        getOversampleNames(),
        ParamDefaults::oversample
    ));
    
    return { params.begin(), params.end() };
}

//==============================================================================
// ★·.·´¯`·.·★ PREPARE / RELEASE ★·.·´¯`·.·★
//==============================================================================

void CLIPZ2KAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    clipper.prepare(sampleRate, samplesPerBlock);
    updateParameters();
    
    // Report latency
    setLatencySamples(static_cast<int>(clipper.getLatencySamples()));
}

void CLIPZ2KAudioProcessor::releaseResources()
{
}

bool CLIPZ2KAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    // Support mono and stereo
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // Input must match output
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}

//==============================================================================
// ★·.·´¯`·.·★ PROCESS BLOCK ★·.·´¯`·.·★
//==============================================================================

void CLIPZ2KAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                          juce::MidiBuffer& /*midiMessages*/)
{
    juce::ScopedNoDenormals noDenormals;
    
    // Update parameters from APVTS
    updateParameters();
    
    // Process audio
    clipper.process(buffer);
}

void CLIPZ2KAudioProcessor::updateParameters()
{
    if (driveParam)     clipper.setDrive(driveParam->load());
    if (ceilingParam)   clipper.setCeiling(ceilingParam->load());
    if (mixParam)       clipper.setMix(mixParam->load());
    if (outputParam)    clipper.setOutput(outputParam->load());
    if (clipModeParam)  clipper.setClipMode(static_cast<int>(clipModeParam->load()));
    
    if (oversampleParam)
    {
        int newOversample = static_cast<int>(oversampleParam->load());
        clipper.setOversampleIndex(newOversample);
        setLatencySamples(static_cast<int>(clipper.getLatencySamples()));
    }
}

//==============================================================================
// ★·.·´¯`·.·★ EDITOR ★·.·´¯`·.·★
//==============================================================================

bool CLIPZ2KAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* CLIPZ2KAudioProcessor::createEditor()
{
    return new CLIPZ2KAudioProcessorEditor(*this);
}

//==============================================================================
// ★·.·´¯`·.·★ STATE ★·.·´¯`·.·★
//==============================================================================

void CLIPZ2KAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void CLIPZ2KAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(apvts.state.getType()))
    {
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

//==============================================================================
// ★·.·´¯`·.·★ PLUGIN INFO ★·.·´¯`·.·★
//==============================================================================

const juce::String CLIPZ2KAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool CLIPZ2KAudioProcessor::acceptsMidi() const  { return false; }
bool CLIPZ2KAudioProcessor::producesMidi() const { return false; }
bool CLIPZ2KAudioProcessor::isMidiEffect() const { return false; }
double CLIPZ2KAudioProcessor::getTailLengthSeconds() const { return 0.0; }

int CLIPZ2KAudioProcessor::getNumPrograms()    { return 1; }
int CLIPZ2KAudioProcessor::getCurrentProgram() { return 0; }
void CLIPZ2KAudioProcessor::setCurrentProgram(int) {}
const juce::String CLIPZ2KAudioProcessor::getProgramName(int) { return {}; }
void CLIPZ2KAudioProcessor::changeProgramName(int, const juce::String&) {}

//==============================================================================
// ★·.·´¯`·.·★ CREATE PLUGIN INSTANCE ★·.·´¯`·.·★
//==============================================================================

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new CLIPZ2KAudioProcessor();
}
