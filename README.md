# Plugin Suite

## Easiest way to get the plugin (no compiler needed)
1. Create a free GitHub account and a new repository.
2. Upload everything in this folder (including the hidden `.github` folder).
3. Open the repo's **Actions** tab, wait for "Build plugins" to finish (about 10 min the first time).
4. Open the finished run, download **Plugins-Windows-VST3**, unzip it.
5. Copy the `.vst3` folder into `C:\Program Files\Common Files\VST3`.
6. In FL Studio: Options > Manage plugins > Find plugins (Verify plugins), then add it from the plugin database.

## Build it yourself
Install CMake and Visual Studio (Windows) or Xcode (Mac), then:

    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release

The VST3 ends up under `build/BusGlue/BusGlue_artefacts/Release/VST3/`.

## Plugins
- BusGlue: VCA-style stereo bus compressor (2/4/10:1, 6 attack and 5 release settings incl. Auto, sidechain HPF, mix, soft saturation)
