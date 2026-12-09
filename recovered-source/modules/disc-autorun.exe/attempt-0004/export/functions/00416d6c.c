/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00416d6c reviewed_launcher_00416d6c
 * Signature and identifiers may be inferred. Body: 00416d6c-00416e09;00416e2e-00416e3d
 * Decompiler message: 
 */

void reviewed_launcher_00416d6c(int *param_1,int *param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x416d87;
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_004157e8);
  if ((char)uVar1 != '\0') {
    puStack_14 = (undefined1 *)0x416d97;
    FUN_00416a2c((int)param_1);
    puStack_18 = &LAB_00416e27;
    uStack_1c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_1c;
    puStack_20 = (undefined1 *)0x416daf;
    puStack_14 = &stack0xfffffffc;
    FUN_00416a2c((int)param_2);
    puStack_24 = &LAB_00416e0a;
    uStack_28 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_28;
    puStack_20 = &stack0xfffffffc;
    FUN_0041650c(DAT_0047d698,param_1,(undefined4 *)param_2[4]);
    FUN_00416ea8(param_1,param_2[6],extraout_ECX);
    if (param_1[7] != param_2[7]) {
      iVar2 = FUN_0041712c((int)param_2);
      FUN_00417148(param_1,iVar2);
    }
    *in_FS_OFFSET = uStack_28;
    puStack_20 = &LAB_00416e11;
    puStack_24 = (undefined1 *)0x416e09;
    FUN_00416a3c((int)param_2);
    return;
  }
  puStack_14 = (undefined1 *)0x416e39;
  FUN_0040fe70(param_1,param_2);
  return;
}

