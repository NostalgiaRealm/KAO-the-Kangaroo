/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042e6c4 FUN_0042e6c4
 * Signature and identifiers may be inferred. Body: 0042e6c4-0042e703
 * Decompiler message: 
 */

void FUN_0042e6c4(int *param_1,int *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x42e6d6;
  FUN_0042ee64((int)param_1);
  puStack_14 = &LAB_0042e704;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = &stack0xfffffffc;
  FUN_0042b7fc(param_1,param_2);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0042e70b;
  puStack_14 = (undefined1 *)0x42e703;
  FUN_0042ee6c(param_1);
  return;
}

