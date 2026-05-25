# KitWizard AI

AI-powered loop library mixer and sample browser VST3 plugin + standalone app for Windows. Built with JUCE 8 + CMake + MSVC 2022.

## What It Does

- **Browse & load** audio files (WAV, MP3, AIFF, FLAC, OGG)
- **Play / Stop** preview with animated waveform display
- **BPM + Key detection** for loaded samples
- **Volume control** per sample
- **Sample list** with click-to-select

---

## Downloads

| Artifact | Path |
|----------|------|
| **VST3 installer** | `I:/Kit Wizard/KitWizardAI/installer/KitWizardAI_v200_Setup.exe` |
| **Standalone exe** | `C:/Users/User/Documents/Apps/KitWizard AI.exe` |
| **VST3 (manual)** | `C:/Program Files/Common Files/VST3/KitWizard AI.vst3` |
| **Source** | `I:/Kit Wizard/KitWizardAI/` |

---

## Quick Start

### VST3 Plugin
Run `KitWizardAI_v200_Setup.exe` → installs both VST3 and standalone. Then load in any DAW (Cubase, FL Studio, Ableton, etc.).

### Standalone
Run `KitWizard AI.exe` directly from `Documents/Apps/`.

---

## Stem Separation (kitwizard-api)

Separate any audio file into stems: **vocals, bass, drums, other** via AI (Demucs htdemucs).

```bash
# Start the API server
cd I:/Kit Wizard/kitwizard-api
C:/Python313/python.exe -m uvicorn main:app --host 0.0.0.0 --port 8000

# Separate a file
curl -X POST http://localhost:8000/separate \
  -F "file=@yourfile.wav" \
  -F "stems=vocals,bass,drums,other"

# Poll status
curl http://localhost:8000/jobs/<job_id>

# Download stems
curl "http://localhost:8000/download/<job_id>/vocals.wav" -o vocals.wav
```

API docs: `http://localhost:8000/docs`

> **Note:** API runs on Python313 (not Python314). Separate stems takes ~60-90s per file on CPU.

---

## Building from Source

### Prerequisites
- Visual Studio 2022 Community (C++ desktop development)
- CMake 3.22+
- JUCE 8 (at `I:/daw-buddy/JUCE/`)
- Python 3.13 (for kitwizard-api)

### Build Plugin + Standalone

```batch
cd I:\Kit Wizard\KitWizardAI
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
cmake -B build -G "Ninja" -DCMAKE_CXX_COMPILER=cl -DCMAKE_C_COMPILER=cl
cmake --build build --config Release
```

Output:
- VST3: `build/KitWizardAI_artefacts/Release/VST3/KitWizard AI.vst3/`
- Standalone: `build/KitWizardAI_artefacts/Release/Standalone/KitWizard AI.exe`

### Build Installer

```batch
"C:\Program Files (x86)\Inno Setup 6\ISCC.exe" I:\Kit Wizard\KitWizardAI\installer\KitWizardAI.iss
```

Output: `I:/Kit Wizard/KitWizardAI/installer/KitWizardAI_v200_Setup.exe`

### Install VST3 Manually

```batch
# To Cubase VST3 folder
cp -r "I:/Kit Wizard/KitWizardAI/build/KitWizardAI_artefacts/Release/VST3/KitWizard AI.vst3" "C:/Program Files/Steinberg/Cubase 12/VST3/"

# To Common VST3 folder (all DAWs)
cp -r "I:/Kit Wizard/KitWizardAI/build/KitWizardAI_artefacts/Release/VST3/KitWizard AI.vst3" "C:/Program Files/Common Files/VST3/"
```

---

## Architecture

```
KitWizardAI/
├── source/
│   ├── Main.cpp              # Plugin entry point
│   ├── PluginProcessor.cpp   # Audio processing (pass-through + volume)
│   ├── PluginEditor.cpp      # UI — dark theme, waveform, controls
│   ├── AudioFilePlayer.cpp   # File loading + playback via JUCE AudioFormatManager
│   └── SampleAnalyzer.cpp    # BPM + key detection
├── CMakeLists.txt            # JUCE + CMake build config
├── installer/
│   └── KitWizardAI.iss        # Inno Setup 6 script
└── build/                    # CMake + MSBuild output
    └── KitWizardAI_artefacts/Release/
        ├── VST3/             # KitWizard AI.vst3
        └── Standalone/      # KitWizard AI.exe
```

**UI Color Scheme:** GitHub dark — `#0d1117` / `#161b22` background, purple `#7c3aed` accent, cyan `#06b6d4`, green `#10b981` play.

---

## kitwizard-api (Stem Separation Backend)

```
I:/Kit Wizard/kitwizard-api/
├── main.py                   # FastAPI app — POST /separate, GET /jobs, GET /download
├── temp/                     # Temp uploaded files
└── output/                   # Separated stems (auto-cleaned after 24h)
```

Endpoints:
- `GET /` — API health
- `GET /health` — health check
- `POST /separate` — upload audio + separate into stems
- `GET /jobs/{job_id}` — poll separation status
- `GET /download/{job_id}/{stem}` — download one stem (stem already has .wav extension)

---

## Landing Pages

- KitWizard EN: `royal-warden-pptf.here.now/`
- KitWizard BG: `mossy-aura-6pyz.here.now/`