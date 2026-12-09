/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004490d0 reviewed_launcher_004490d0
 * Signature and identifiers may be inferred. Body: 004490d0-004491ac
 * Decompiler message: 
 */

void reviewed_launcher_004490d0(int *param_1,char param_2)

{
  int *piVar1;
  undefined4 extraout_ECX;
  byte extraout_DL;
  undefined4 extraout_EDX;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  if ((HMODULE)0x20 < (HMODULE)piVar1[0x24]) {
    FreeLibrary((HMODULE)piVar1[0x24]);
  }
  if (((piVar1[9] != 0) && ((char)piVar1[0x25] != '\0')) && (piVar1[0x10] != 0)) {
    FUN_0044a86c((int)piVar1,2,0);
  }
  *(undefined1 *)((int)piVar1 + 0x8d) = 0;
  FUN_0044aea4((int)piVar1);
  FUN_0044a884((int)piVar1,'\0');
  FUN_00414320(piVar1,extraout_DL & 0xfc);
  FUN_0044a298((int)piVar1,extraout_EDX,extraout_ECX,0x449574,(int)piVar1);
  if (((HWND)piVar1[9] != (HWND)0x0) && ((char)piVar1[0x25] != '\0')) {
    if (*PTR_DAT_0047cbc0 != '\0') {
      SendMessageA((HWND)piVar1[9],0x80,1,0);
    }
    DestroyWindow((HWND)piVar1[9]);
  }
  if (piVar1[0xd] != 0) {
    FUN_00441c78(piVar1[0xd]);
  }
  FUN_00402e44((int *)piVar1[0x26]);
  FUN_00402e44((int *)piVar1[0x20]);
  FUN_00402e44((int *)piVar1[0x22]);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

