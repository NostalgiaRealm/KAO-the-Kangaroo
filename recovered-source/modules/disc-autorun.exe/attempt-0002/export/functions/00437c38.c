/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437c38 FUN_00437c38
 * Signature and identifiers may be inferred. Body: 00437c38-00437ca1
 * Decompiler message: 
 */

void FUN_00437c38(int *param_1,char param_2)

{
  int *piVar1;
  int iVar2;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  while (0 < (int)((undefined4 *)piVar1[0x10])[2]) {
    iVar2 = FUN_0040f948((undefined4 *)piVar1[0x10]);
    FUN_00438bd0((int)piVar1,iVar2);
  }
  FUN_00402e44((int *)piVar1[0x11]);
  FUN_00437f94(piVar1);
  FUN_00402e44((int *)piVar1[0x10]);
  piVar1[0x10] = 0;
  if ((int *)piVar1[0x12] != (int *)0x0) {
    FUN_00402e44((int *)piVar1[0x12]);
  }
  FUN_00414320(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

