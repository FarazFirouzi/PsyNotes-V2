#include "PluginProcessor.h"
#include "PluginEditor.h"

PsyNotesAudioProcessor::PsyNotesAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
}

const juce::String PsyNotesAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool PsyNotesAudioProcessor::acceptsMidi() const      { return false; }
bool PsyNotesAudioProcessor::producesMidi() const     { return false; }
bool PsyNotesAudioProcessor::isMidiEffect() const     { return false; }
double PsyNotesAudioProcessor::getTailLengthSeconds() const { return 0.0; }

int PsyNotesAudioProcessor::getNumPrograms()          { return 1; }
int PsyNotesAudioProcessor::getCurrentProgram()       { return 0; }
void PsyNotesAudioProcessor::setCurrentProgram (int)  {}
const juce::String PsyNotesAudioProcessor::getProgramName (int) { return {}; }
void PsyNotesAudioProcessor::changeProgramName (int, const juce::String&) {}

void PsyNotesAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused (sampleRate, samplesPerBlock);
}

void PsyNotesAudioProcessor::releaseResources() {}

bool PsyNotesAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto mainOut = layouts.getMainOutputChannelSet();
    if (mainOut != juce::AudioChannelSet::mono()
        && mainOut != juce::AudioChannelSet::stereo())
        return false;

    return layouts.getMainInputChannelSet() == mainOut;
}

void PsyNotesAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    const auto totalNumInputChannels  = getTotalNumInputChannels();
    const auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
}

bool PsyNotesAudioProcessor::hasEditor() const { return true; }

juce::AudioProcessorEditor* PsyNotesAudioProcessor::createEditor()
{
    return new PsyNotesAudioProcessorEditor (*this);
}

void PsyNotesAudioProcessor::setNoteStateJson (const juce::String& json)
{
    const juce::ScopedLock sl (stateLock);
    noteStateJson = json;
}

juce::String PsyNotesAudioProcessor::getNoteStateJson() const
{
    const juce::ScopedLock sl (stateLock);
    return noteStateJson;
}

void PsyNotesAudioProcessor::setBrowserUrl (const juce::String& url)
{
    const juce::ScopedLock sl (stateLock);
    if (url.isNotEmpty())
        browserUrl = url;
}

juce::String PsyNotesAudioProcessor::getBrowserUrl() const
{
    const juce::ScopedLock sl (stateLock);
    return browserUrl;
}

void PsyNotesAudioProcessor::setViewMode (const juce::String& mode)
{
    const juce::ScopedLock sl (stateLock);
    if (mode == "notes" || mode == "split" || mode == "web")
        viewMode = mode;
}

juce::String PsyNotesAudioProcessor::getViewMode() const
{
    const juce::ScopedLock sl (stateLock);
    return viewMode;
}

void PsyNotesAudioProcessor::setOnStateLoadedCallback (std::function<void()> callback)
{
    const juce::ScopedLock sl (callbackLock);
    onStateLoaded = std::move (callback);
}

void PsyNotesAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    juce::XmlElement xml ("PsyNotesState");
    xml.setAttribute ("version", 2);
    xml.setAttribute ("stateJson", getNoteStateJson());
    xml.setAttribute ("browserUrl", getBrowserUrl());
    xml.setAttribute ("viewMode", getViewMode());
    copyXmlToBinary (xml, destData);
}

void PsyNotesAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    const auto xml = getXmlFromBinary (data, sizeInBytes);
    if (xml != nullptr && xml->hasTagName ("PsyNotesState"))
    {
        setNoteStateJson (xml->getStringAttribute ("stateJson"));
        setBrowserUrl (xml->getStringAttribute ("browserUrl", "https://www.google.com"));
        setViewMode (xml->getStringAttribute ("viewMode", "notes"));

        std::function<void()> cb;
        {
            const juce::ScopedLock sl (callbackLock);
            cb = onStateLoaded;
        }

        if (cb != nullptr)
        {
            juce::MessageManager::callAsync (std::move (cb));
        }
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PsyNotesAudioProcessor();
}
