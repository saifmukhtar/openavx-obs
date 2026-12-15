#ifndef Name
  #define Name "openavx-obs"
#endif
#ifndef DisplayName
  #define DisplayName "OpenAVX for OBS Studio"
#endif
#ifndef Version
  #define Version "0.2.1"
#endif
#ifndef Author
  #define Author "Saif Mukhtar"
#endif
#ifndef Website
  #define Website "https://github.com/saifmukhtar/openavx-obs"
#endif
#ifndef OutputName
  #define OutputName "openavx-obs-0.2.1-windows-x64"
#endif
#ifndef ProjectRoot
  #define ProjectRoot "..\.."
#endif
#ifndef SourceDir
  #define SourceDir "..\..\release\RelWithDebInfo"
#endif
#ifndef OutputDir
  #define OutputDir "..\..\release"
#endif

[Setup]
AppId={{8E3C6B42-9F5B-4B4A-9B9A-6D8E4A2F1C01}
AppName={#DisplayName}
AppVersion={#Version}
AppPublisher={#Author}
AppPublisherURL={#Website}
AppSupportURL={#Website}/issues
AppUpdatesURL={#Website}/releases
DefaultDirName={commonappdata}\obs-studio\plugins
DisableProgramGroupPage=yes
DisableDirPage=no
DirExistsWarning=no
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
CloseApplications=yes
LicenseFile={#ProjectRoot}\LICENSE
OutputDir={#OutputDir}
OutputBaseFilename={#OutputName}-setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
UninstallDisplayName={#DisplayName}

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Files]
Source: "{#SourceDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs
