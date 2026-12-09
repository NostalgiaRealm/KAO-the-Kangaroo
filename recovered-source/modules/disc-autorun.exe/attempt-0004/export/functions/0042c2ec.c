/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c2ec FUN_0042c2ec
 * Signature and identifiers may be inferred. Body: 0042c2ec-0042c340
 * Decompiler message: 
 */

void FUN_0042c2ec(int param_1,uint *param_2)

{
  undefined *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  uint *local_8;
  
  puStack_14 = &stack0xfffffffc;
  local_8 = (uint *)0x0;
  uVar2 = 1;
  puStack_18 = &LAB_0042c341;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_0042c2bc(param_1,(int *)&local_8);
  FUN_00403e78(local_8,param_2);
  if (!(bool)uVar2) {
    puVar1 = FUN_00403f2c((undefined *)param_2);
    FUN_0042c298(param_1,puVar1);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0042c348;
  puStack_18 = (undefined1 *)0x42c340;
  FUN_00403ae8((int *)&local_8);
  return;
}

