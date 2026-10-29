/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041650c FUN_0041650c
 * Signature and identifiers may be inferred. Body: 0041650c-00416567
 * Decompiler message: 
 */

void FUN_0041650c(int param_1,int *param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x416522;
  FUN_004162e8(param_1);
  puStack_1c = &LAB_00416568;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puVar1 = (undefined4 *)param_2[4];
  if (param_3 != puVar1) {
    param_3[1] = param_3[1] + 1;
    param_2[4] = (int)param_3;
    puStack_18 = &stack0xfffffffc;
    FUN_00403020(param_2,extraout_EDX,extraout_ECX);
    FUN_004163e4(param_1,puVar1);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0041656f;
  puStack_1c = (undefined1 *)0x416567;
  FUN_004162f4(param_1);
  return;
}

