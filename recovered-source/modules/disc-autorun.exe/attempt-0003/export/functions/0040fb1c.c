/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040fb1c reviewed_launcher_0040fb1c
 * Signature and identifiers may be inferred. Body: 0040fb1c-0040fb7d
 * Decompiler message: 
 */

void reviewed_launcher_0040fb1c(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_18;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_0040fc20((int)piVar1);
  uStackY_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_18;
  FUN_00402e44((int *)piVar1[1]);
  FUN_00402e34(piVar1,extraout_DL & 0xfc);
  *in_FS_OFFSET = uStackY_18;
  FUN_0040fc84((int)piVar1);
  uStackY_18 = 0x40fb7d;
  DeleteCriticalSection((LPCRITICAL_SECTION)(piVar1 + 2));
  return;
}

