/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000cfc5 FUN_1000cfc5
 * Signature and identifiers may be inferred. Body: 1000cfc5-1000d04d
 * Decompiler message: 
 */

int __cdecl FUN_1000cfc5(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  HMODULE hModule;
  int iVar1;
  
  iVar1 = 0;
  if (DAT_100ded30 == (FARPROC)0x0) {
    hModule = LoadLibraryA("user32.dll");
    if (hModule != (HMODULE)0x0) {
      DAT_100ded30 = GetProcAddress(hModule,"MessageBoxA");
      if (DAT_100ded30 != (FARPROC)0x0) {
        DAT_100ded34 = GetProcAddress(hModule,"GetActiveWindow");
        DAT_100ded38 = GetProcAddress(hModule,"GetLastActivePopup");
        goto LAB_1000d014;
      }
    }
    iVar1 = 0;
  }
  else {
LAB_1000d014:
    if (DAT_100ded34 != (FARPROC)0x0) {
      iVar1 = (*DAT_100ded34)();
      if ((iVar1 != 0) && (DAT_100ded38 != (FARPROC)0x0)) {
        iVar1 = (*DAT_100ded38)(iVar1);
      }
    }
    iVar1 = (*DAT_100ded30)(iVar1,param_1,param_2,param_3);
  }
  return iVar1;
}

