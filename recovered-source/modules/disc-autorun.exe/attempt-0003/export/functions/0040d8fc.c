/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040d8fc FUN_0040d8fc
 * Signature and identifiers may be inferred. Body: 0040d8fc-0040d943
 * Decompiler message: 
 */

void FUN_0040d8fc(int *param_1,int param_2,LPCSTR param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  OLECHAR *local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_8 = (OLECHAR *)0x0;
  puStack_1c = &LAB_0040d944;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_004042b4((BSTR)&local_8,param_3);
  FUN_0040d8bc(param_1,param_2,local_8);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0040d94b;
  puStack_1c = (undefined1 *)0x40d943;
  FUN_004041ac(&local_8);
  return;
}

