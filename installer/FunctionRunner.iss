; Script do Inno Setup para gerar o instalador oficial do Function Runner (Cartao 17)
; Compilacao: abrir no Inno Setup Compiler ou executar "ISCC.exe installer\FunctionRunner.iss"
; Pre-requisito: compilar FunctionRunner.sln em modo Release | x64

#define MyAppName "Function Runner - Graph Parkour"
#define MyAppShortName "Function Runner"
#define MyAppVersion "1.0.0"
#define MyAppPublisher "EFM SOFTWARE DEVELOPMENT"
#define MyAppExeName "FunctionRunner.exe"
#define ReleaseDir "..\FunctionRunner\x64\Release"

[Setup]
AppId={{4EE6B5AF-74CF-4E0C-AA28-970AD1337B78}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
SetupIconFile=..\FunctionRunner\icone.ico
UninstallDisplayIcon={app}\{#MyAppExeName}
; Instala na pasta local do usuario para permitir gravacao de hiscores.dat sem exigir administrador
DefaultDirName={localappdata}\FunctionRunner
DefaultGroupName={#MyAppShortName}
AllowNoIcons=yes
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir=Output
OutputBaseFilename=Setup_FunctionRunner
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

[Languages]
Name: "brazilianportuguese"; MessagesFile: "compiler:Languages\BrazilianPortuguese.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"

[Files]
; Executavel compilado em modo Release (x64)
Source: "{#ReleaseDir}\{#MyAppExeName}"; DestDir: "{app}"; Flags: ignoreversion
; DLLs do Allegro 5 necessarias para rodar em maquinas limpas
Source: "{#ReleaseDir}\*.dll"; DestDir: "{app}"; Flags: ignoreversion
; Pasta assets/ completa (sprites, fundos, fontes TTF e arquivos de audio WAV)
Source: "{#ReleaseDir}\assets\*"; DestDir: "{app}\assets"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\{#MyAppShortName}"; Filename: "{app}\{#MyAppExeName}"; WorkingDir: "{app}"
Name: "{group}\{cm:UninstallProgram,{#MyAppShortName}}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppShortName}"; Filename: "{app}\{#MyAppExeName}"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppShortName, '&', '&&')}}"; WorkingDir: "{app}"; Flags: nowait postinstall skipifsilent

[UninstallDelete]
; Remove tambem o arquivo de recordes criado durante o jogo ao desinstalar
Type: files; Name: "{app}\hiscores.dat"
