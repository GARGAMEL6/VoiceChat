; Скрипт установщика для VoiceClient
#define MyAppName "Voice Chat Client"
#define MyAppVersion "1.0"
#define MyAppPublisher "Dmitriy"
#define MyAppExeName "VoiceClient.exe"

[Setup]
AppId={{A1B2C3D4-E5F6-7890-1234-567890ABCDEF}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
AllowNoIcons=yes
OutputDir=.\installer_output
OutputBaseFilename=VoiceClient_Setup
Compression=lzma
SolidCompression=yes
WizardStyle=modern

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "russian"; MessagesFile: "compiler:Languages\Russian.isl"

[Files]
; Копируем всё из папки сборки клиента
; ВАЖНО: Путь к твоей папке build!
Source: "C:\Program Files (x86)\dev\VoiceChat\client\build\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

; Копируем дефолтный settings.ini (если его нет в папке установки)
Source: "C:\Program Files (x86)\dev\VoiceChat\client\build\settings.ini"; DestDir: "{app}"; Flags: onlyifdoesntexist skipifsourcedoesntexist

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"
Name: "{group}\Настройки сервера"; Filename: "{app}\settings.ini"; Comment: "Открыть файл настроек"
Name: "{commondesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppName, '&', '&&')}}"; Flags: nowait postinstall skipifsilent