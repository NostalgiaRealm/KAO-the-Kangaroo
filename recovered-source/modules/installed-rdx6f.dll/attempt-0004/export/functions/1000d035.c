/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000d035 FUN_1000d035
 * Signature and identifiers may be inferred. Body: 1000d035-1000d0bd
 * Decompiler message: 
 */

int __cdecl FUN_1000d035(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  HMODULE hModule;
  int iVar1;
  
  iVar1 = 0;
  if (DAT_100ded28 == (FARPROC)0x0) {
    hModule = LoadLibraryA("user32.dll");
    if (hModule != (HMODULE)0x0) {
      DAT_100ded28 = GetProcAddress(hModule,"MessageBoxA");
      if (DAT_100ded28 != (FARPROC)0x0) {
        DAT_100ded2c = GetProcAddress(hModule,"GetActiveWindow");
        DAT_100ded30 = GetProcAddress(hModule,"GetLastActivePopup");
        goto LAB_1000d084;
      }
    }
    iVar1 = 0;
  }
  else {
LAB_1000d084:
    if (DAT_100ded2c != (FARPROC)0x0) {
      iVar1 = (*DAT_100ded2c)();
      if ((iVar1 != 0) && (DAT_100ded30 != (FARPROC)0x0)) {
        iVar1 = (*DAT_100ded30)(iVar1);
      }
    }
    iVar1 = (*DAT_100ded28)(iVar1,param_1,param_2,param_3);
  }
  return iVar1;
}

