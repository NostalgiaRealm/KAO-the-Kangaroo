/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455ffc FUN_00455ffc
 * Signature and identifiers may be inferred. Body: 00455ffc-00456058
 * Decompiler message: 
 */

void FUN_00455ffc(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  int iVar3;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int local_8;
  
  puStack_14 = &stack0xfffffffc;
  local_8 = 0;
  puStack_18 = &LAB_00456059;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar3 = param_2;
  FUN_0042c2bc(param_2,&local_8);
  iVar1 = local_8;
  iVar2 = FUN_00455784(param_2);
  FUN_004107dc((int *)param_1[0x84],iVar2,iVar1,iVar3);
  (**(code **)(*param_1 + 0xc0))();
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00456060;
  puStack_18 = (undefined1 *)0x456058;
  FUN_00403ae8(&local_8);
  return;
}

