; Script Inno Setup pour générer TOP_MUSIK_FX_Setup.exe (Assistant d'installation Windows)
[Setup]
AppName=TOP MUSIK FX
AppVersion=1.0.0
AppPublisher=TOP MUSIK AI STUDIO
DefaultDirName={commoncf64}\VST3
DisableDirPage=no
DefaultGroupName=TOP MUSIK FX
OutputDir=dist_installer
OutputBaseFilename=TOP_MUSIK_FX_Setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin

[Languages]
Name: "french"; MessagesFile: "compiler:Languages\French.isl"

[Files]
Source: "build\TopMusikFX_artefacts\Release\VST3\TOP MUSIK FX.vst3\*"; DestDir: "{app}\TOP MUSIK FX.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs

[Messages]
WelcomeLabel2=Cet assistant va installer le plugin VST3 TOP MUSIK FX (Reverse, Pause/Brake et Reverb) dans votre dossier VST3 pour Cubase, FL Studio, Ableton Live, Studio One et Reaper.
FinishedLabel=Installation terminée ! Ouvrez votre logiciel d'enregistrement et relancez le scan des plugins VST3 pour utiliser TOP MUSIK FX.
