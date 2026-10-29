/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000eb20 ___crtMessageBoxA
 * Signature and identifiers may be inferred. Body: 1000eb20-1000ebb1
 * Decompiler message: 
 */

/* Library Function - Single Match
    ___crtMessageBoxA
   
   Library: Visual Studio 1998 Release */

int __cdecl ___crtMessageBoxA(LPCSTR _LpText,LPCSTR _LpCaption,UINT _UType)

{
  HMODULE hModule;
  int iVar1;
  
  iVar1 = 0;
  if (DAT_100175c4 != (FARPROC)0x0) {
LAB_1000eb6f:
    if (DAT_100175c8 != (FARPROC)0x0) {
      iVar1 = (*DAT_100175c8)();
    }
    if ((iVar1 != 0) && (DAT_100175cc != (FARPROC)0x0)) {
      iVar1 = (*DAT_100175cc)(iVar1);
    }
    iVar1 = (*DAT_100175c4)(iVar1,_LpText,_LpCaption,_UType);
    return iVar1;
  }
  hModule = LoadLibraryA(s_user32_dll_10017600);
  if (hModule != (HMODULE)0x0) {
    DAT_100175c4 = GetProcAddress(hModule,s_MessageBoxA_100175f4);
    if (DAT_100175c4 != (FARPROC)0x0) {
      DAT_100175c8 = GetProcAddress(hModule,s_GetActiveWindow_100175e4);
      DAT_100175cc = GetProcAddress(hModule,s_GetLastActivePopup_100175d0);
      goto LAB_1000eb6f;
    }
  }
  return 0;
}

