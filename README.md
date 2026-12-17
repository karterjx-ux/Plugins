# Plugin Suite

## Install on Windows
1. Download the `Jexy-Plugins-Windows-Installer` artifact from a successful Actions build and extract it.
2. Run `Jexy-Plugins-Setup.exe` and approve the Windows administrator prompt. It installs each VST3 to `C:\Program Files\Common Files\VST3`.
3. In FL Studio, open **Options > Manage plugins > Find plugins**.

## Build it yourself
Install CMake and Visual Studio (Windows) or Xcode (Mac), then:

    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release

The VST3 ends up under `build/BusGlue/BusGlue_artefacts/Release/VST3/`.

## Plugins
- Jexy-VCA-BusGlue: stereo bus compression with ratio, attack, release, sidechain HPF, makeup, and mix
- Jexy-FET-Compressor: fast, punchy stereo compression
- Jexy-Parametric-EQ: low, mid, and high tone shaping
- Jexy-Plate-Reverb: dense plate-style ambience with damping and width
- Jexy-Stereo-Delay: independent stereo delay with feedback and mix
- Jexy-Tape-Saturation: soft harmonic saturation with tone and mix
