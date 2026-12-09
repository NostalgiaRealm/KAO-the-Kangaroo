/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041b4b8 reviewed_launcher_0041b4b8
 * Signature and identifiers may be inferred. Body: 0041b4b8-0041b511
 * Decompiler message: 
 */

void reviewed_launcher_0041b4b8(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  if (piVar1[5] != 0) {
    FUN_0041b224(piVar1[5]);
    DeleteObject((HGDIOBJ)piVar1[5]);
    piVar1[5] = 0;
  }
  (**(code **)*piVar1)();
  if ((HANDLE)piVar1[0x19] != (HANDLE)0x0) {
    CloseHandle((HANDLE)piVar1[0x19]);
  }
  FUN_0040c3b4(piVar1 + 0x1b);
  FUN_00402e34(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

