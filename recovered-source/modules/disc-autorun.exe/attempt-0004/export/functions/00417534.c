/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00417534 reviewed_launcher_00417534
 * Signature and identifiers may be inferred. Body: 00417534-004175a6;004175cb-004175da
 * Decompiler message: 
 */

void reviewed_launcher_00417534(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x41754f;
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_00415a64);
  if ((char)uVar1 != '\0') {
    puStack_14 = (undefined1 *)0x41755b;
    FUN_00416a2c((int)param_1);
    puStack_18 = &LAB_004175c4;
    uStack_1c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_1c;
    puStack_20 = (undefined1 *)0x417573;
    puStack_14 = &stack0xfffffffc;
    FUN_00416a2c((int)param_2);
    puStack_24 = &LAB_004175a7;
    uStack_28 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_28;
    puStack_20 = &stack0xfffffffc;
    FUN_0041650c(DAT_0047d6a0,param_1,(undefined4 *)param_2[4]);
    *in_FS_OFFSET = uStack_28;
    puStack_20 = &LAB_004175ae;
    puStack_24 = (undefined1 *)0x4175a6;
    FUN_00416a3c((int)param_2);
    return;
  }
  puStack_14 = (undefined1 *)0x4175d6;
  FUN_0040fe70(param_1,param_2);
  return;
}

