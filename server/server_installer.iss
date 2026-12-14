; Скрипт установщика для VoiceServer
#define MyAppName "Voice Chat Server"
#define MyAppVersion "1.0"
#define MyAppPublisher "Dmitriy"
#define MyAppExeName "VoiceServer.exe"

[Setup]
AppId={{B2C3D4E5-F6A7-8901-2345-678901BCDEF0}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={autopf}\{#MyAppName}
DisableProgramGroupPage=yes
OutputDir=.\installer_output
OutputBaseFilename=VoiceServer_Setup
Compression=lzma
SolidCompression=yes
WizardStyle=modern
PrivilegesRequired=admin

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "russian"; MessagesFile: "compiler:Languages\Russian.isl"

[Files]
Source: "C:\Program Files (x86)\dev\VoiceChat\server\build\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Run]
; Открытие портов в брандмауэре
Filename: "netsh"; Parameters: "advfirewall firewall add rule name=""VoiceChat Server TCP"" dir=in action=allow protocol=TCP localport=9000"; Flags: runhidden waituntilterminated
Filename: "netsh"; Parameters: "advfirewall firewall add rule name=""VoiceChat Server UDP"" dir=in action=allow protocol=UDP localport=9001"; Flags: runhidden waituntilterminated

[Icons]
Name: "{commondesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked