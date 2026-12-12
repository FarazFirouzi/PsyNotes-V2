#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include <optional>
#include "PluginProcessor.h"

class PsyNotesWebView final : public juce::WebBrowserComponent
{
public:
    using juce::WebBrowserComponent::WebBrowserComponent;

    bool pageAboutToLoad (const juce::String& newURL) override
    {
        if (newURL.startsWithIgnoreCase ("https://"))
        {
            const auto root = juce::WebBrowserComponent::getResourceProviderRoot();
            if (! newURL.startsWithIgnoreCase (root))
            {
                juce::URL (newURL).launchInDefaultBrowser();
                return false;
            }
        }
        return true;
    }
};

class PsyNotesAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit PsyNotesAudioProcessorEditor (PsyNotesAudioProcessor&);
    ~PsyNotesAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    juce::WebBrowserComponent::Options createWebOptions();
    std::optional<juce::WebBrowserComponent::Resource> getResource (const juce::String& url) const;
    void pushStateToWebView();

    PsyNotesAudioProcessor& audioProcessor;
    PsyNotesWebView webView;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PsyNotesAudioProcessorEditor)
};
