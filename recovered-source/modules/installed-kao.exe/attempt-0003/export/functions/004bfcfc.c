/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bfcfc FUN_004bfcfc
 * Signature and identifiers may be inferred. Body: 004bfcfc-004bfd84
 * Decompiler message: 
 */

int FUN_004bfcfc(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  HMODULE hModule;
  int iVar1;
  
  iVar1 = 0;
  if (DAT_00647e14 == (FARPROC)0x0) {
    hModule = (HMODULE)CallDLL("user32.dll");
    if (hModule != (HMODULE)0x0) {
      DAT_00647e14 = GetProcAddress(hModule,"MessageBoxA");
      if (DAT_00647e14 != (FARPROC)0x0) {
        DAT_00647e18 = GetProcAddress(hModule,"GetActiveWindow");
        DAT_00647e1c = GetProcAddress(hModule,"GetLastActivePopup");
        goto LAB_004bfd4b;
      }
    }
    iVar1 = 0;
  }
  else {
LAB_004bfd4b:
    if (DAT_00647e18 != (FARPROC)0x0) {
      iVar1 = (*DAT_00647e18)();
      if ((iVar1 != 0) && (DAT_00647e1c != (FARPROC)0x0)) {
        iVar1 = (*DAT_00647e1c)(iVar1);
      }
    }
    iVar1 = (*DAT_00647e14)(iVar1,param_1,param_2,param_3);
  }
  return iVar1;
}

