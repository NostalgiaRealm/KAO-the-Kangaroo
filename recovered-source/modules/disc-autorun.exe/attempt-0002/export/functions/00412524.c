/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00412524 FUN_00412524
 * Signature and identifiers may be inferred. Body: 00412524-00412595
 * Decompiler message: 
 */

void FUN_00412524(int param_1,undefined4 param_2,uint param_3)

{
  uint extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int local_c;
  char local_5;
  
  puStack_14 = &stack0xfffffffc;
  local_c = 0;
  puStack_18 = &LAB_00412596;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00412088(param_1,6,param_3);
  FUN_00412488(param_1,(undefined4 *)&local_5,1);
  if (local_5 != '\x01') {
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -1;
    FUN_00413b48(param_1,&local_c,extraout_ECX);
    FUN_0041201c();
  }
  FUN_00412488(param_1,(undefined4 *)&local_5,1);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0041259d;
  puStack_18 = (undefined1 *)0x412595;
  FUN_00403ae8(&local_c);
  return;
}

