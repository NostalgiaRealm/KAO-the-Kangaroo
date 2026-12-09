/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00431f2c FUN_00431f2c
 * Signature and identifiers may be inferred. Body: 00431f2c-00431f7c
 * Decompiler message: 
 */

void FUN_00431f2c(int *param_1,int param_2,int param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x431f41;
  FUN_0042ee64((int)param_1);
  puStack_18 = &LAB_00431f7d;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = &stack0xfffffffc;
  FUN_00431ee4((int)param_1,param_2,param_3);
  FUN_0042bf38(param_1,param_2,param_3);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00431f84;
  puStack_18 = (undefined1 *)0x431f7c;
  FUN_0042ee6c(param_1);
  return;
}

