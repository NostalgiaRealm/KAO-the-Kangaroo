; Included by electron-builder (buildResources = desktop). Wine's PowerShell stub returns success for
; every query, including "exit 1", so electron-builder's "is the app running" check always says yes
; under Wine: the installer shows "the game is running" and a silent install (/S) quits with
; code 2 without installing (docs/building.md). Same fix as RedCat SuperKarts, the A2 Racer 4, A2 Racer III and
; RedCat Kleuter ports. On Windows the normal check stays; under Wine (ntdll exports
; wine_get_version) nsProcess looks for the app's own executable instead.
; The custom hook disables the automatic inclusion of GetProcessInfo and the pid variable.
!include "getProcessInfo.nsh"
Var pid

!macro customCheckAppRunning
  System::Call 'kernel32::GetModuleHandleW(w "ntdll.dll") p.r0'
  System::Call 'kernel32::GetProcAddress(p r0, m "wine_get_version") p.r0'
  ${If} $0 == 0
    !insertmacro IS_POWERSHELL_AVAILABLE
    !insertmacro _CHECK_APP_RUNNING
  ${Else}
    ; Check for the executable itself and let the user close it safely.
    kaoCheckProcess:
      ${nsProcess::FindProcess} "${APP_EXECUTABLE_FILENAME}" $R0
      ${nsProcess::Unload}
      ${If} $R0 == 0
        MessageBox MB_RETRYCANCEL|MB_ICONEXCLAMATION "$(appCannotBeClosed)" /SD IDCANCEL IDRETRY kaoCheckProcess
        SetErrorLevel 2
        Quit
      ${EndIf}
  ${EndIf}
!macroend
