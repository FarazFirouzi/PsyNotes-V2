#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include <functional>
#include <optional>
#include "PluginProcessor.h"

class PsyBrowserWebView final : public juce::WebBrowserComponent
{
public:
    explicit PsyBrowserWebView (const juce::WebBrowserComponent::Options& opts)
        : juce::WebBrowserComponent (opts)
    {
    }

    std::function<void (const juce::String&)> onUrlChanged;

    bool pageAboutToLoad (const juce::String& newURL) override
    {
        notifyUrl (newURL);
        return true;
    }

    void pageFinishedLoading (const juce::String& url) override
    {
        notifyUrl (url);
    }

    void newWindowAttemptingToLoad (const juce::String& newURL) override
    {
        if (newURL.startsWithIgnoreCase ("http://") || newURL.startsWithIgnoreCase ("https://"))
        {
            juce::Component::SafePointer<PsyBrowserWebView> safeThis (this);
            juce::MessageManager::callAsync ([safeThis, newURL]
            {
                if (safeThis != nullptr)
                    safeThis->goToURL (newURL);
            });
        }
    }

private:
    void notifyUrl (const juce::String& url)
    {
        if (onUrlChanged != nullptr && (url.startsWithIgnoreCase ("http://") || url.startsWithIgnoreCase ("https://")))
        {
            auto callback = onUrlChanged;
            juce::MessageManager::callAsync ([fn = std::move (callback), url] { fn (url); });
        }
    }
};

class NavButton final : public juce::Button
{
public:
    enum class IconType { back, forward, reload, home, go };

    NavButton (const juce::String& name, IconType type)
        : juce::Button (name), iconType (type)
    {
        setMouseCursor (juce::MouseCursor::PointingHandCursor);
    }

    void setDarkTheme (bool dark)
    {
        isDark = dark;
        repaint();
    }

    void paintButton (juce::Graphics& g, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;

private:
    IconType iconType;
    bool isDark { true };
};

class BrowserBar final : public juce::Component
{
public:
    BrowserBar();

    std::function<void()> onBack;
    std::function<void()> onForward;
    std::function<void()> onReload;
    std::function<void()> onHome;
    std::function<void (const juce::String&)> onNavigate;

    void setUrlText (const juce::String& url);
    juce::String getUrlText() const;
    void setDarkTheme (bool dark);

    void paint (juce::Graphics& g) override;
    void resized() override;

private:
    NavButton backBtn { "Back", NavButton::IconType::back };
    NavButton forwardBtn { "Forward", NavButton::IconType::forward };
    NavButton reloadBtn { "Reload", NavButton::IconType::reload };
    NavButton homeBtn { "Home", NavButton::IconType::home };
    NavButton goBtn { "Go", NavButton::IconType::go };
    juce::TextEditor urlInput;
    bool isDark { true };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BrowserBar)
};

class PsyNotesAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit PsyNotesAudioProcessorEditor (PsyNotesAudioProcessor&);
    ~PsyNotesAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    enum class ViewMode { notes, split, web };

    juce::WebBrowserComponent::Options createNoteWebOptions();
    juce::WebBrowserComponent::Options createBrowserWebOptions();
    std::optional<juce::WebBrowserComponent::Resource> getResource (const juce::String& url) const;

    void applyViewMode (const juce::String& modeStr, bool notifyWebView);
    void applyTheme (bool dark);
    void navigateBrowserTo (const juce::String& rawInput);
    void ensureBrowserInitialized();
    void pushStateToWebView();

    static juce::String normalizeUrlOrSearch (const juce::String& raw);

    PsyNotesAudioProcessor& audioProcessor;
    juce::ComponentBoundsConstrainer boundsConstrainer;
    juce::WebBrowserComponent noteWebView;
    BrowserBar browserBar;
    PsyBrowserWebView browserWebView;
    juce::ResizableCornerComponent resizeCorner;

    ViewMode currentMode { ViewMode::notes };
    bool isDarkTheme { true };
    bool browserInitialized { false };

    static constexpr int kHeaderBarHeight = 52;
    static constexpr int kBrowserBarHeight = 44;
    static constexpr int kBottomBarHeight = 20;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PsyNotesAudioProcessorEditor)
};
