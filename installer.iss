; Script do Instalador do FaceDoom para PortableApps
; Controle Facial para Doom (1993)

[Setup]
; Informações do programa
AppName=FaceDoom
AppVersion=1.0
AppPublisher=Raphael Viana
AppPublisherURL=https://github.com/rapha18f/FaceDoom
AppSupportURL=https://github.com/rapha18f/FaceDoom/issues
AppUpdatesURL=https://github.com/rapha18f/FaceDoom

; Nome do instalador (PAF - PortableApps Format)
OutputDir=.
OutputBaseFilename=FaceDoom_1.0_Portable

; Configurações - DETECTA O PORTABLEAPPS AUTOMATICAMENTE
DefaultDirName={code:GetPortableAppsDir}\FaceDoom
DefaultGroupName=FaceDoom
AllowNoIcons=yes
UsePreviousAppDir=yes

; Ícones
SetupIconFile=facedoom.ico
UninstallDisplayIcon={app}\FaceDoom.exe

; Compressão
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

; Tamanho estimado
ExtraDiskSpaceRequired=50000000

; Idiomas
ShowLanguageDialog=yes
LanguageDetectionMethod=uilanguage

[Languages]
Name: "brazilianportuguese"; MessagesFile: "compiler:Languages\BrazilianPortuguese.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Criar ícone na área de trabalho"; GroupDescription: "Ícones adicionais:"
Name: "quicklaunchicon"; Description: "Criar ícone na barra de inicialização rápida"; GroupDescription: "Ícones adicionais:"; Flags: unchecked

[Files]
; Executável principal
Source: "build-facial\FaceDoom.exe"; DestDir: "{app}"; Flags: ignoreversion

; DLLs necessárias
Source: "H:\PortableApps\msys64\mingw64\bin\libstdc++-6.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "H:\PortableApps\msys64\mingw64\bin\libgcc_s_seh-1.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "H:\PortableApps\msys64\mingw64\bin\libwinpthread-1.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "H:\PortableApps\msys64\mingw64\bin\libopencv_core-413.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "H:\PortableApps\msys64\mingw64\bin\libopencv_highgui-413.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "H:\PortableApps\msys64\mingw64\bin\libopencv_imgproc-413.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "H:\PortableApps\msys64\mingw64\bin\libopencv_imgcodecs-413.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "H:\PortableApps\msys64\mingw64\bin\libopencv_videoio-413.dll"; DestDir: "{app}"; Flags: ignoreversion

; Arquivos de detecção facial
Source: "H:\PortableApps\msys64\mingw64\share\opencv4\haarcascades\haarcascade_frontalface_default.xml"; DestDir: "{app}\haarcascades"; Flags: ignoreversion
Source: "H:\PortableApps\msys64\mingw64\share\opencv4\haarcascades\haarcascade_eye.xml"; DestDir: "{app}\haarcascades"; Flags: ignoreversion
Source: "H:\PortableApps\msys64\mingw64\share\opencv4\haarcascades\haarcascade_smile.xml"; DestDir: "{app}\haarcascades"; Flags: ignoreversion

; Documentação
Source: "README.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "FaceDoomControls.txt"; DestDir: "{app}"; Flags: ignoreversion

; Arquivo de configuração do PortableApps
Source: "FaceDoomPortable.ini"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
; Ícones no menu iniciar
Name: "{group}\FaceDoom"; Filename: "{app}\FaceDoom.exe"
Name: "{group}\Desinstalar FaceDoom"; Filename: "{uninstallexe}"

; Ícones adicionais
Name: "{commondesktop}\FaceDoom"; Filename: "{app}\FaceDoom.exe"; Tasks: desktopicon
Name: "{userappdata}\Microsoft\Internet Explorer\Quick Launch\FaceDoom"; Filename: "{app}\FaceDoom.exe"; Tasks: quicklaunchicon

[Run]
; Executar após instalação
Filename: "{app}\FaceDoom.exe"; Description: "Executar FaceDoom"; Flags: nowait postinstall skipifsilent

[Code]
function GetPortableAppsDir(Param: string): string;
var
  InstallPath: string;
begin
  // Verifica se está rodando do PortableApps
  if FileExists('PortableApps.com.ini') then
  begin
    // Se o installer está na pasta do PortableApps
    InstallPath := ExtractFilePath(ExpandConstant('{src}'));
    if Pos('PortableApps', InstallPath) > 0 then
    begin
      Result := InstallPath;
      Exit;
    end;
  end;
  
  // Se não, procura em locais comuns
  if DirExists('H:\PortableApps') then
    Result := 'H:\PortableApps'
  else if DirExists('C:\PortableApps') then
    Result := 'C:\PortableApps'
  else if DirExists('D:\PortableApps') then
    Result := 'D:\PortableApps'
  else
    Result := ExpandConstant('{pf}\PortableApps');
end;