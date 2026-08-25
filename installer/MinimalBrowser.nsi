Unicode True
RequestExecutionLevel admin
Name "Minimal Browser"
OutFile "MinimalBrowser-Setup.exe"
InstallDir "$PROGRAMFILES64\Minimal Browser"
InstallDirRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Minimal Browser" "InstallLocation"
SetCompressor /SOLID lzma
ManifestDPIAware true
!include MUI2.nsh
!include WinVer.nsh
!include x64.nsh
!define APP_EXE "MinimalBrowser.exe"
VIProductVersion "1.1.0.0"
VIAddVersionKey "ProductName" "Minimal Browser"
VIAddVersionKey "ProductVersion" "1.1.0"
VIAddVersionKey "FileDescription" "Minimal desktop web browser"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"
Function .onInit
 ${IfNot} ${RunningX64}
  MessageBox MB_ICONSTOP "Minimal Browser requires 64-bit Windows 10 or Windows 11."
  Abort
 ${EndIf}
 ${IfNot} ${AtLeastWin10}
  MessageBox MB_ICONSTOP "Minimal Browser requires Windows 10 or newer."
  Abort
 ${EndIf}
FunctionEnd
Section
 SetOutPath "$INSTDIR"
 File /r "${__FILEDIR__}\..\release\*"
 WriteUninstaller "$INSTDIR\Uninstall.exe"
 CreateDirectory "$SMPROGRAMS\Minimal Browser"
 CreateShortcut "$SMPROGRAMS\Minimal Browser\Minimal Browser.lnk" "$INSTDIR\${APP_EXE}"
 CreateShortcut "$DESKTOP\Minimal Browser.lnk" "$INSTDIR\${APP_EXE}"
 WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Minimal Browser" "DisplayName" "Minimal Browser"
 WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Minimal Browser" "DisplayVersion" "1.1.0"
 WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Minimal Browser" "Publisher" "Minimal Browser Project"
 WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Minimal Browser" "InstallLocation" "$INSTDIR"
 WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Minimal Browser" "UninstallString" '"$INSTDIR\Uninstall.exe"'
SectionEnd
Section "Uninstall"
 Delete "$DESKTOP\Minimal Browser.lnk"
 Delete "$SMPROGRAMS\Minimal Browser\Minimal Browser.lnk"
 RMDir "$SMPROGRAMS\Minimal Browser"
 DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Minimal Browser"
 RMDir /r "$INSTDIR"
SectionEnd
