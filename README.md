# DJ Audio Player

A desktop DJ audio player project built with JUCE and C++. It contains two deck interfaces, audio playback controls, waveform and transport handling, BPM detection, custom styling, and audio format support.

## Build locally

### Prerequisites

- JUCE installed locally
- Projucer and a C++ desktop toolchain such as Visual Studio on Windows or Xcode on macOS

### Steps

1. Open `DJ.jucer` in Projucer.
2. Choose your desktop exporter and save the generated project files.
3. Open the generated project in your IDE and build the Debug or Release target.
4. Run the application from the IDE.

The repository includes the generated `JuceLibraryCode` sources. Audio assets and a library folder can be selected from inside the application after the first launch.

## Tech

- C++
- JUCE
- Audio playback and processing APIs
