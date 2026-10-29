/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10004765 FUN_10004765
 * Signature and identifiers may be inferred. Body: 10004765-100047ed
 * Decompiler message: 
 */

int __cdecl FUN_10004765(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  HMODULE hModule;
  int iVar1;
  
  iVar1 = 0;
  if (DAT_10008048 == (FARPROC)0x0) {
    hModule = LoadLibraryA("user32.dll");
    if (hModule != (HMODULE)0x0) {
      DAT_10008048 = GetProcAddress(hModule,"MessageBoxA");
      if (DAT_10008048 != (FARPROC)0x0) {
        DAT_1000804c = GetProcAddress(hModule,"GetActiveWindow");
        DAT_10008050 = GetProcAddress(hModule,"GetLastActivePopup");
        goto LAB_100047b4;
      }
    }
    iVar1 = 0;
  }
  else {
LAB_100047b4:
    if (DAT_1000804c != (FARPROC)0x0) {
      iVar1 = (*DAT_1000804c)();
      if ((iVar1 != 0) && (DAT_10008050 != (FARPROC)0x0)) {
        iVar1 = (*DAT_10008050)(iVar1);
      }
    }
    iVar1 = (*DAT_10008048)(iVar1,param_1,param_2,param_3);
  }
  return iVar1;
}

