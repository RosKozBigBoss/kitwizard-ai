[Setup]
AppName=KitWizard AI
AppVersion=2.0.0
AppVerName=KitWizard AI v2.0.0
AppPublisher=HiT sHoP
AppPublisherURL=https://hitshop.bg
DefaultDirName={autopf}\KitWizard AI
DefaultGroupName=KitWizard AI
OutputDir=I:\Kit Wizard\KitWizardAI\installer
OutputBaseFilename=KitWizardAI_v200_Setup
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
UninstallDisplayIcon={app}\KitWizard AI.exe
VersionInfoVersion=2.0.0
VersionInfoCompany=HiT sHoP
VersionInfoDescription=AI-powered kit creation and sample generation VST3 plugin + standalone
VersionInfoProductName=KitWizard AI
VersionInfoProductVersion=2.0.0

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "bulgarian"; MessagesFile: "compiler:Languages\Bulgarian.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked
Name: "vst3install"; Description: "Install VST3 plugin"; GroupDescription: "Plugin installation:"; Flags: checkedonce

[Files]
Source: "I:\Kit Wizard\KitWizardAI\build\KitWizardAI_artefacts\Release\Standalone\KitWizard AI.exe"; DestDir: "{app}"; DestName: "KitWizard AI.exe"; Flags: ignoreversion
Source: "I:\Kit Wizard\KitWizardAI\build\KitWizardAI_artefacts\Release\VST3\KitWizard AI.vst3"; DestDir: "{commonpf}\VST3"; DestName: "KitWizard AI.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs; Tasks: vst3install

[Icons]
Name: "{autoprograms}\KitWizard AI"; Filename: "{app}\KitWizard AI.exe"
Name: "{autodesktop}\KitWizard AI"; Filename: "{app}\KitWizard AI.exe"; Tasks: desktopicon

[Run]
Filename: "{app}\KitWizard AI.exe"; Description: "Launch KitWizard AI"; Flags: nowait postinstall skipifsilent

[UninstallDelete]
Type: filesandordirs; Name: "{app}"
Type: filesandordirs; Name: "{commonpf}\VST3\KitWizard AI.vst3"; Tasks: vst3install

[Code]
function InitializeSetup(): Boolean;
begin
  Result := True;
end;