/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003b3e FUN_10003b3e
 * Signature and identifiers may be inferred. Body: 10003b3e-10003bc6
 * Decompiler message: 
 */

int __cdecl FUN_10003b3e(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  HMODULE hModule;
  int iVar1;
  
  iVar1 = 0;
  if (DAT_1000a5dc == (FARPROC)0x0) {
    hModule = LoadLibraryA("user32.dll");
    if (hModule != (HMODULE)0x0) {
      DAT_1000a5dc = GetProcAddress(hModule,"MessageBoxA");
      if (DAT_1000a5dc != (FARPROC)0x0) {
        DAT_1000a5e0 = GetProcAddress(hModule,"GetActiveWindow");
        DAT_1000a5e4 = GetProcAddress(hModule,"GetLastActivePopup");
        goto LAB_10003b8d;
      }
    }
    iVar1 = 0;
  }
  else {
LAB_10003b8d:
    if (DAT_1000a5e0 != (FARPROC)0x0) {
      iVar1 = (*DAT_1000a5e0)();
      if ((iVar1 != 0) && (DAT_1000a5e4 != (FARPROC)0x0)) {
        iVar1 = (*DAT_1000a5e4)(iVar1);
      }
    }
    iVar1 = (*DAT_1000a5dc)(iVar1,param_1,param_2,param_3);
  }
  return iVar1;
}

