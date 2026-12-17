#define AppName "Jexy Plugins"
#define AppVersion "0.1.0"

[Setup]
AppId={{A7B96D15-4FF3-4DF7-B1D3-EF62B4EB68A2}
AppName={#AppName}
AppVersion={#AppVersion}
PrivilegesRequired=admin
ArchitecturesInstallIn64BitMode=x64
DefaultDirName={commoncf}\VST3
Uninstallable=no
OutputDir=out
OutputBaseFilename=Jexy-Plugins-Setup
Compression=lzma
SolidCompression=yes

[Files]
Source: "out\Jexy-VCA-BusGlue.vst3\*"; DestDir: "{commoncf}\VST3\Jexy-VCA-BusGlue.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion
Source: "out\Jexy-FET-Compressor.vst3\*"; DestDir: "{commoncf}\VST3\Jexy-FET-Compressor.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion
Source: "out\Jexy-Parametric-EQ.vst3\*"; DestDir: "{commoncf}\VST3\Jexy-Parametric-EQ.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion
Source: "out\Jexy-Plate-Reverb.vst3\*"; DestDir: "{commoncf}\VST3\Jexy-Plate-Reverb.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion
Source: "out\Jexy-Stereo-Delay.vst3\*"; DestDir: "{commoncf}\VST3\Jexy-Stereo-Delay.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion
Source: "out\Jexy-Tape-Saturation.vst3\*"; DestDir: "{commoncf}\VST3\Jexy-Tape-Saturation.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion
