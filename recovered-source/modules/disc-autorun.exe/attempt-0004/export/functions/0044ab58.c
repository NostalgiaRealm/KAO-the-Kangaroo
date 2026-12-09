/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044ab58 FUN_0044ab58
 * Signature and identifiers may be inferred. Body: 0044ab58-0044abdc;0044abe4-0044abe8
 * Decompiler message: 
 */

void FUN_0044ab58(int *param_1,uint *param_2)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined1 in_ZF;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x44ab6c;
  FUN_00403e78((uint *)param_1[0x11],param_2);
  if (!(bool)in_ZF) {
    puStack_14 = (undefined1 *)0x44ab78;
    FUN_00403b3c(param_1 + 0x11,param_2);
    if (*(short *)((int)param_1 + 0xd2) == 0) {
      puStack_14 = (undefined1 *)0x44aba0;
      piVar1 = FUN_0042755c((int *)&PTR_reviewed_launcher_0043756c_004274c0,'\x01',param_1);
      puStack_14 = (undefined1 *)0x44abad;
      FUN_00437758(piVar1,param_2);
      puStack_18 = &LAB_0044abdd;
      uStack_1c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_1c;
      puStack_14 = &stack0xfffffffc;
      FUN_00403020(piVar1,extraout_EDX,extraout_ECX);
      *in_FS_OFFSET = uStack_1c;
      puStack_14 = (undefined1 *)0x44abe4;
      puStack_18 = (undefined1 *)0x44abdc;
      FUN_00402e44(piVar1);
      return;
    }
    puStack_14 = (undefined1 *)0x44ab90;
    (*(code *)param_1[0x34])(param_1[0x35],param_1);
  }
  return;
}

