#include "PluginEditor.h"
#include "BinaryData.h"
#include <cstddef>
#include <vector>

namespace
{
std::vector<std::byte> toByteVector (const char* data, int size)
{
    if (data == nullptr || size <= 0)
        return {};

    const auto* start = reinterpret_cast<const std::byte*> (data);
    return { start, start + static_cast<std::ptrdiff_t> (size) };
}
} // namespace

// =============================================================================
// NavButton
// =============================================================================
void NavButton::paintButton (juce::Graphics& g, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    auto bounds = getLocalBounds().toFloat().reduced (1.0f);
    const auto radius = bounds.getHeight() * 0.5f;

    if (iconType == IconType::go)
    {
        juce::ColourGradient grad (
            juce::Colour (0xffff4b5c), bounds.getTopLeft(),
            juce::Colour (0xffb91c1c), bounds.getBottomRight(), false);
        g.setGradientFill (grad);
        if (shouldDrawButtonAsDown)
            g.setOpacity (0.82f);
        else if (shouldDrawButtonAsHighlighted)
            g.setOpacity (0.94f);
        g.fillRoundedRectangle (bounds, radius);

        g.setColour (juce::Colours::white);
        g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
        g.drawText ("Go", getLocalBounds(), juce::Justification::centred, false);
        return;
    }

    if (shouldDrawButtonAsDown)
        g.setColour (isDark ? juce::Colour (0xff3a3d40) : juce::Colour (0xffd5dce6));
    else if (shouldDrawButtonAsHighlighted)
        g.setColour (isDark ? juce::Colour (0xff2c2e31) : juce::Colour (0xffe4eaf3));
    else
        g.setColour (juce::Colours::transparentBlack);

    g.fillRoundedRectangle (bounds, radius);

    const auto fg = isDark ? juce::Colour (0xffd4d6da) : juce::Colour (0xff334155);
    g.setColour (fg);

    const auto cx = bounds.getCentreX();
    const auto cy = bounds.getCentreY();
    juce::Path p;

    switch (iconType)
    {
        case IconType::back:
            p.startNewSubPath (cx + 2.5f, cy - 4.5f);
            p.lineTo (cx - 2.5f, cy);
            p.lineTo (cx + 2.5f, cy + 4.5f);
            g.strokePath (p, juce::PathStrokeType (1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            break;

        case IconType::forward:
            p.startNewSubPath (cx - 2.5f, cy - 4.5f);
            p.lineTo (cx + 2.5f, cy);
            p.lineTo (cx - 2.5f, cy + 4.5f);
            g.strokePath (p, juce::PathStrokeType (1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            break;

        case IconType::reload:
            p.addCentredArc (cx, cy, 4.8f, 4.8f, 0.0f, 0.45f, 5.45f, true);
            g.strokePath (p, juce::PathStrokeType (1.7f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            {
                juce::Path arrow;
                arrow.startNewSubPath (cx + 1.8f, cy - 5.8f);
                arrow.lineTo (cx + 4.6f, cy - 3.6f);
                arrow.lineTo (cx + 1.5f, cy - 2.2f);
                g.strokePath (arrow, juce::PathStrokeType (1.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            }
            break;

        case IconType::home:
            p.startNewSubPath (cx - 5.5f, cy - 0.5f);
            p.lineTo (cx, cy - 5.5f);
            p.lineTo (cx + 5.5f, cy - 0.5f);
            p.startNewSubPath (cx - 3.8f, cy - 1.5f);
            p.lineTo (cx - 3.8f, cy + 4.8f);
            p.lineTo (cx + 3.8f, cy + 4.8f);
            p.lineTo (cx + 3.8f, cy - 1.5f);
            g.strokePath (p, juce::PathStrokeType (1.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            break;

        case IconType::go:
            break;
    }
}

// =============================================================================
// BrowserBar
// =============================================================================
BrowserBar::BrowserBar()
{
    addAndMakeVisible (backBtn);
    addAndMakeVisible (forwardBtn);
    addAndMakeVisible (reloadBtn);
    addAndMakeVisible (homeBtn);
    addAndMakeVisible (urlInput);
    addAndMakeVisible (goBtn);

    backBtn.setTooltip ("Back");
    forwardBtn.setTooltip ("Forward");
    reloadBtn.setTooltip ("Reload");
    homeBtn.setTooltip ("Google Home");
    goBtn.setTooltip ("Open URL or Search");

    backBtn.onClick    = [this] { if (onBack) onBack(); };
    forwardBtn.onClick = [this] { if (onForward) onForward(); };
    reloadBtn.onClick  = [this] { if (onReload) onReload(); };
    homeBtn.onClick    = [this] { if (onHome) onHome(); };
    goBtn.onClick      = [this] { if (onNavigate) onNavigate (urlInput.getText()); };

    urlInput.setMultiLine (false);
    urlInput.setReturnKeyStartsNewLine (false);
    urlInput.setScrollbarsShown (false);
    urlInput.setFont (juce::Font (juce::FontOptions (13.0f)));
    urlInput.setIndents (10, 6);
    urlInput.setSelectAllWhenFocused (true);
    urlInput.onReturnKey = [this]
    {
        if (onNavigate)
            onNavigate (urlInput.getText());
    };

    setDarkTheme (true);
}

void BrowserBar::setUrlText (const juce::String& url)
{
    if (! urlInput.hasKeyboardFocus (true))
        urlInput.setText (url, juce::dontSendNotification);
}

void BrowserBar::setDarkTheme (bool dark)
{
    isDark = dark;
    backBtn.setDarkTheme (dark);
    forwardBtn.setDarkTheme (dark);
    reloadBtn.setDarkTheme (dark);
    homeBtn.setDarkTheme (dark);
    goBtn.setDarkTheme (dark);

    if (dark)
    {
        urlInput.setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff131314));
        urlInput.setColour (juce::TextEditor::textColourId, juce::Colour (0xffe3e3e3));
        urlInput.setColour (juce::TextEditor::outlineColourId, juce::Colour (0xff35373a));
        urlInput.setColour (juce::TextEditor::focusedOutlineColourId, juce::Colour (0xffef4444));
        urlInput.setColour (juce::CaretComponent::caretColourId, juce::Colour (0xfff87171));
        urlInput.setTextToShowWhenEmpty ("Enter URL (e.g. youtube.com, genius.com) or search...", juce::Colour (0xff74777d));
    }
    else
    {
        urlInput.setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xffffffff));
        urlInput.setColour (juce::TextEditor::textColourId, juce::Colour (0xff1f1f1f));
        urlInput.setColour (juce::TextEditor::outlineColourId, juce::Colour (0xffcbd5e1));
        urlInput.setColour (juce::TextEditor::focusedOutlineColourId, juce::Colour (0xffdc2626));
        urlInput.setColour (juce::CaretComponent::caretColourId, juce::Colour (0xffdc2626));
        urlInput.setTextToShowWhenEmpty ("Enter URL (e.g. youtube.com, genius.com) or search...", juce::Colour (0xff94a3b8));
    }
    urlInput.applyFontToAllText (juce::Font (juce::FontOptions (13.0f)));
    repaint();
}

void BrowserBar::paint (juce::Graphics& g)
{
    g.fillAll (isDark ? juce::Colour (0xff1e1f20) : juce::Colour (0xfff1f5f9));
    g.setColour (isDark ? juce::Colour (0x18ffffff) : juce::Colour (0x180f172a));
    g.fillRect (0, getHeight() - 1, getWidth(), 1);
}

void BrowserBar::resized()
{
    auto area = getLocalBounds().reduced (8, 7);
    const int btnSize = area.getHeight();

    backBtn.setBounds (area.removeFromLeft (btnSize));
    area.removeFromLeft (3);
    forwardBtn.setBounds (area.removeFromLeft (btnSize));
    area.removeFromLeft (3);
    reloadBtn.setBounds (area.removeFromLeft (btnSize));
    area.removeFromLeft (3);
    homeBtn.setBounds (area.removeFromLeft (btnSize));
    area.removeFromLeft (8);

    goBtn.setBounds (area.removeFromRight (44));
    area.removeFromRight (6);

    urlInput.setBounds (area);
}

// =============================================================================
// PsyNotesAudioProcessorEditor
// =============================================================================
PsyNotesAudioProcessorEditor::PsyNotesAudioProcessorEditor (PsyNotesAudioProcessor& p)
    : AudioProcessorEditor (&p),
      audioProcessor (p),
      noteWebView (createNoteWebOptions()),
      browserWebView (createBrowserWebOptions()),
      resizeCorner (this, &boundsConstrainer)
{
    addAndMakeVisible (noteWebView);
    addChildComponent (browserBar);
    addChildComponent (browserWebView);
    addAndMakeVisible (resizeCorner);

    browserBar.onBack    = [this] { browserWebView.goBack(); };
    browserBar.onForward = [this] { browserWebView.goForward(); };
    browserBar.onReload  = [this] { browserWebView.refresh(); };
    browserBar.onHome    = [this] { navigateBrowserTo ("https://www.google.com"); };
    browserBar.onNavigate = [this] (const juce::String& text) { navigateBrowserTo (text); };

    browserWebView.onUrlChanged = [safeThis = juce::Component::SafePointer<PsyNotesAudioProcessorEditor> (this)] (const juce::String& url)
    {
        if (safeThis != nullptr)
        {
            safeThis->browserBar.setUrlText (url);
            safeThis->audioProcessor.setBrowserUrl (url);
        }
    };

    // Explicit resize handle + shared constrainer in our uncovered bottom strip so WebView2 never blocks resizing in FL Studio
    boundsConstrainer.setSizeLimits (540, 460, 1800, 1200);
    setConstrainer (&boundsConstrainer);
    setResizable (true, false);
    setSize (860, 640);

    audioProcessor.setOnStateLoadedCallback ([safeThis = juce::Component::SafePointer<PsyNotesAudioProcessorEditor> (this)]
    {
        if (safeThis != nullptr)
        {
            safeThis->pushStateToWebView();
            safeThis->applyViewMode (safeThis->audioProcessor.getViewMode(), true);
        }
    });

    browserBar.setUrlText (audioProcessor.getBrowserUrl());
    applyViewMode (audioProcessor.getViewMode(), false);

    noteWebView.goToURL (juce::WebBrowserComponent::getResourceProviderRoot());
}

PsyNotesAudioProcessorEditor::~PsyNotesAudioProcessorEditor()
{
    audioProcessor.setOnStateLoadedCallback (nullptr);
}

juce::WebBrowserComponent::Options PsyNotesAudioProcessorEditor::createNoteWebOptions()
{
    auto options = juce::WebBrowserComponent::Options{}
        .withNativeIntegrationEnabled()
        .withKeepPageLoadedWhenBrowserIsHidden()
        .withResourceProvider ([this] (const juce::String& url)
        {
            return getResource (url);
        })
        .withEventListener ("saveState", [this] (const juce::var& payload)
        {
            if (payload.isString())
                audioProcessor.setNoteStateJson (payload.toString());
            else
                audioProcessor.setNoteStateJson (juce::JSON::toString (payload, true));
        })
        .withEventListener ("requestState", [this] (const juce::var&)
        {
            pushStateToWebView();
        })
        .withEventListener ("setViewMode", [this] (const juce::var& payload)
        {
            juce::String modeStr;
            if (payload.isString())
                modeStr = payload.toString();
            else if (payload.isObject())
                modeStr = payload.getProperty ("mode", "notes").toString();

            applyViewMode (modeStr, false);
        })
        .withEventListener ("setTheme", [this] (const juce::var& payload)
        {
            juce::String themeStr = "dark";
            if (payload.isString())
                themeStr = payload.toString();
            else if (payload.isObject())
                themeStr = payload.getProperty ("theme", "dark").toString();

            applyTheme (themeStr != "light");
        });

#if JUCE_WINDOWS
    auto userDataDir = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                           .getChildFile ("PsyNotes")
                           .getChildFile ("WebView2_Notes");
    userDataDir.createDirectory();

    options = options
        .withBackend (juce::WebBrowserComponent::Options::Backend::webview2)
        .withWinWebView2Options (
            juce::WebBrowserComponent::Options::WinWebView2{}
                .withUserDataFolder (userDataDir)
                .withBackgroundColour (juce::Colour (0xff131314)));
#endif

    return options;
}

juce::WebBrowserComponent::Options PsyNotesAudioProcessorEditor::createBrowserWebOptions()
{
    auto options = juce::WebBrowserComponent::Options{}
        .withKeepPageLoadedWhenBrowserIsHidden();

#if JUCE_WINDOWS
    auto userDataDir = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                           .getChildFile ("PsyNotes")
                           .getChildFile ("WebView2_Browser");
    userDataDir.createDirectory();

    options = options
        .withBackend (juce::WebBrowserComponent::Options::Backend::webview2)
        .withWinWebView2Options (
            juce::WebBrowserComponent::Options::WinWebView2{}
                .withUserDataFolder (userDataDir)
                .withBackgroundColour (juce::Colour (0xff131314)));
#endif

    return options;
}

std::optional<juce::WebBrowserComponent::Resource>
PsyNotesAudioProcessorEditor::getResource (const juce::String& url) const
{
    const auto resourceToRetrieve = (url == "/" || url.isEmpty())
        ? juce::String { "index.html" }
        : url.fromFirstOccurrenceOf ("/", false, false);

    if (resourceToRetrieve == "index.html")
    {
        return juce::WebBrowserComponent::Resource {
            toByteVector (BinaryData::index_html, BinaryData::index_htmlSize),
            "text/html; charset=utf-8"
        };
    }

    return std::nullopt;
}

juce::String PsyNotesAudioProcessorEditor::normalizeUrlOrSearch (const juce::String& raw)
{
    const auto trimmed = raw.trim();
    if (trimmed.isEmpty())
        return "https://www.google.com";

    if (trimmed.startsWithIgnoreCase ("http://") || trimmed.startsWithIgnoreCase ("https://"))
        return trimmed;

    const bool hasSpaces = trimmed.containsAnyOf (" \t\r\n");
    const bool looksLikeDomain = (! hasSpaces) && trimmed.containsChar ('.');

    if (looksLikeDomain)
        return "https://" + trimmed;

    return "https://www.google.com/search?q=" + juce::URL::addEscapeChars (trimmed, true);
}

void PsyNotesAudioProcessorEditor::navigateBrowserTo (const juce::String& rawInput)
{
    const auto target = normalizeUrlOrSearch (rawInput);
    browserInitialized = true;
    browserBar.setUrlText (target);
    audioProcessor.setBrowserUrl (target);
    browserWebView.goToURL (target);
}

void PsyNotesAudioProcessorEditor::ensureBrowserInitialized()
{
    if (! browserInitialized)
    {
        browserInitialized = true;
        const auto savedUrl = audioProcessor.getBrowserUrl();
        const auto target = savedUrl.isNotEmpty() ? savedUrl : juce::String ("https://www.google.com");
        browserBar.setUrlText (target);
        browserWebView.goToURL (target);
    }
}

void PsyNotesAudioProcessorEditor::applyViewMode (const juce::String& modeStr, bool notifyWebView)
{
    if (modeStr == "split")
        currentMode = ViewMode::split;
    else if (modeStr == "web")
        currentMode = ViewMode::web;
    else
        currentMode = ViewMode::notes;

    const juce::String normalizedMode =
        currentMode == ViewMode::split ? "split" :
        currentMode == ViewMode::web   ? "web"   : "notes";

    audioProcessor.setViewMode (normalizedMode);

    const bool showBrowser = (currentMode != ViewMode::notes);
    browserBar.setVisible (showBrowser);
    browserWebView.setVisible (showBrowser);

    if (showBrowser)
        ensureBrowserInitialized();

    resized();
    repaint();

    if (notifyWebView)
    {
        juce::DynamicObject::Ptr obj = new juce::DynamicObject();
        obj->setProperty ("mode", normalizedMode);
        noteWebView.emitEventIfBrowserIsVisible ("syncViewMode", juce::var (obj.get()));
    }
}

void PsyNotesAudioProcessorEditor::applyTheme (bool dark)
{
    isDarkTheme = dark;
    browserBar.setDarkTheme (dark);
    repaint();
}

void PsyNotesAudioProcessorEditor::pushStateToWebView()
{
    const auto json = audioProcessor.getNoteStateJson();
    if (json.isNotEmpty())
    {
        const auto parsed = juce::JSON::parse (json);
        if (! parsed.isVoid())
        {
            if (parsed.isObject())
            {
                const auto themeVal = parsed.getProperty ("theme", "dark").toString();
                applyTheme (themeVal != "light");
            }
            noteWebView.emitEventIfBrowserIsVisible ("loadState", parsed);
        }
    }

    juce::DynamicObject::Ptr modeObj = new juce::DynamicObject();
    modeObj->setProperty ("mode", audioProcessor.getViewMode());
    noteWebView.emitEventIfBrowserIsVisible ("syncViewMode", juce::var (modeObj.get()));
}

void PsyNotesAudioProcessorEditor::paint (juce::Graphics& g)
{
    const auto bg = isDarkTheme ? juce::Colour (0xff131314) : juce::Colour (0xfff6f8fc);
    const auto barBg = isDarkTheme ? juce::Colour (0xff191a1c) : juce::Colour (0xffeef2f8);
    const auto borderCol = isDarkTheme ? juce::Colour (0x18ffffff) : juce::Colour (0x180f172a);
    const auto mutedCol = isDarkTheme ? juce::Colour (0xff74777d) : juce::Colour (0xff64748b);

    g.fillAll (bg);

    auto bottomStrip = getLocalBounds().removeFromBottom (kBottomBarHeight);
    g.setColour (barBg);
    g.fillRect (bottomStrip);

    g.setColour (borderCol);
    g.fillRect (bottomStrip.getX(), bottomStrip.getY(), bottomStrip.getWidth(), 1);

    g.setColour (mutedCol);
    g.setFont (juce::Font (juce::FontOptions (11.0f)));
    g.drawText ("PsyNotes  |  Drag bottom-right corner to resize",
                bottomStrip.reduced (10, 0).withTrimmedRight (24),
                juce::Justification::centredLeft, false);

    if (currentMode == ViewMode::split)
    {
        const int splitX = getWidth() / 2;
        g.setColour (borderCol);
        g.fillRect (splitX, 0, 1, getHeight() - kBottomBarHeight);
    }
}

void PsyNotesAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();
    auto bottomStrip = bounds.removeFromBottom (kBottomBarHeight);
    resizeCorner.setBounds (bottomStrip.removeFromRight (kBottomBarHeight));
    resizeCorner.toFront (false);

    switch (currentMode)
    {
        case ViewMode::notes:
            noteWebView.setBounds (bounds);
            break;

        case ViewMode::split:
        {
            const int leftWidth = bounds.getWidth() / 2;
            noteWebView.setBounds (bounds.removeFromLeft (leftWidth));
            bounds.removeFromLeft (1); // subtle divider
            browserBar.setBounds (bounds.removeFromTop (kBrowserBarHeight));
            browserWebView.setBounds (bounds);
            break;
        }

        case ViewMode::web:
            noteWebView.setBounds (bounds.removeFromTop (kHeaderBarHeight));
            browserBar.setBounds (bounds.removeFromTop (kBrowserBarHeight));
            browserWebView.setBounds (bounds);
            break;
    }
}
