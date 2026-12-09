/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00445f08 reviewed_launcher_00445f08
 * Signature and identifiers may be inferred. Body: 00445f08-00445f91
 * Decompiler message: 
 */

void reviewed_launcher_00445f08(int *param_1,int param_2)

{
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x445f20;
  FUN_00417acc(param_1[0x88]);
  puStack_14 = &LAB_00445fb5;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_1c = (undefined1 *)0x445f3e;
  puStack_10 = &stack0xfffffffc;
  FUN_00417fa4((int *)param_1[0x88],param_2);
  puStack_20 = &LAB_00445f92;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  if (param_1[0x8e] == 0) {
    puStack_1c = &stack0xfffffffc;
    FUN_00403020(param_1,extraout_EDX,extraout_ECX);
  }
  else {
    puStack_1c = &stack0xfffffffc;
    (**(code **)(*(int *)param_1[0x8e] + 0x28))();
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00445f99;
  puStack_20 = (undefined1 *)0x445f91;
  FUN_00417fa4((int *)param_1[0x88],0);
  return;
}

