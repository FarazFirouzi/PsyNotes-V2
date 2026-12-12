#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <functional>

class PsyNotesAudioProcessor final : public juce::AudioProcessor
{
public:
    PsyNotesAudioProcessor();
    ~PsyNotesAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    using juce::AudioProcessor::processBlock;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    void setNoteStateJson (const juce::String& json);
    juce::String getNoteStateJson() const;

    void setBrowserUrl (const juce::String& url);
    juce::String getBrowserUrl() const;

    void setViewMode (const juce::String& mode);
    juce::String getViewMode() const;

    void setOnStateLoadedCallback (std::function<void()> callback);

private:
    mutable juce::CriticalSection stateLock;
    juce::String noteStateJson;
    juce::String browserUrl { "https://www.google.com" };
    juce::String viewMode { "notes" };

    juce::CriticalSection callbackLock;
    std::function<void()> onStateLoaded;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PsyNotesAudioProcessor)
};
