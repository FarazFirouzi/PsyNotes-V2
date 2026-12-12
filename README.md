# PsyNotes VST3

**PsyNotes** is a modernized notepad VST3 plugin for DAWs (FL Studio, Ableton Live, Reaper, etc.) with full right-to-left (Farsi/Persian) BiDi support, multi-note tabs, typography & color controls, and an HTTPS link importer—saving notes directly inside each DAW project file.

## Build Your Ready-to-Use `.vst3` on GitHub Actions

1. **Unzip** `PsyNotes-VST3-v2.zip`.
2. Create a fresh GitHub repository at [github.com/new](https://github.com/new) (e.g., `PsyNotes-v2`).
3. Click **"uploading an existing file"** and drag **all files and folders** from inside the unzipped folder (`CMakeLists.txt`, `README.md`, `Source/`, `web/`, and `.github/`) into GitHub, then click **Commit changes**.
   - **Make sure `.github` is uploaded!** On Windows File Explorer, enable **View > Show > Hidden items**. On macOS Finder, press `Cmd + Shift + .`.
4. Open the **Actions** tab, wait for **Build PsyNotes VST3** to turn green, click the run, and download `PsyNotes-Windows-VST3` or `PsyNotes-macOS-VST3` under **Artifacts**.

## Install in FL Studio

1. Unzip the downloaded artifact and copy `PsyNotes.vst3` into:
   - **Windows:** `C:\Program Files\Common Files\VST3\`
   - **macOS:** `/Library/Audio/Plug-Ins/VST3/`
2. Open FL Studio → **Options > Manage plugins** → **Find installed plugins**.
3. Load **PsyNotes** on any Mixer track.
