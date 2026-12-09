/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458f78 FUN_00458f78
 * Signature and identifiers may be inferred. Body: 00458f78-00458fd8;00458fe3-0045902b;00459044-00459066
 * Decompiler message: 
 */

void FUN_00458f78(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 *local_14;
  undefined1 local_d;
  undefined4 *local_c;
  undefined4 *local_8;
  
  local_14 = (undefined4 *)0x0;
  puStack_24 = (undefined1 *)0x458f94;
  local_c = param_2;
  local_8 = param_1;
  FUN_00403f1c((int)param_1);
  puStack_24 = (undefined1 *)0x458f9c;
  FUN_00403f1c((int)local_c);
  puStack_28 = &LAB_00459067;
  local_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_2c;
  local_d = 1;
  puStack_34 = &LAB_00458fd9;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_24 = &stack0xfffffffc;
  if (DAT_0047d8a0 != (int *)0x0) {
    puStack_30 = &stack0xfffffffc;
    puStack_24 = &stack0xfffffffc;
    FUN_00402e44(DAT_0047d8a0);
  }
  *in_FS_OFFSET = uStack_38;
  puStack_34 = &LAB_0045902c;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = &stack0xfffffffc;
  FUN_00403db4((int *)&local_14,local_c,(undefined4 *)"data\\Launcher.lng");
  DAT_0047d8a0 = FUN_0044e95c((int *)&PTR_FUN_0044e900,'\x01',local_14);
  FUN_00403b3c(&DAT_0047d89c,local_8);
  *in_FS_OFFSET = uStack_38;
  *in_FS_OFFSET = local_2c;
  puStack_24 = &LAB_0045906e;
  puStack_28 = (undefined1 *)0x459059;
  FUN_00403ae8((int *)&local_14);
  puStack_28 = (undefined1 *)0x459066;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

