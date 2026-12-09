/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455300 reviewed_launcher_00455300
 * Signature and identifiers may be inferred. Body: 00455300-004553dd
 * Decompiler message: 
 */

void reviewed_launcher_00455300(int *param_1,int param_2)

{
  int iVar1;
  int nSavedDC;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  
  iVar1 = *(int *)(param_2 + 8);
  nSavedDC = SaveDC(*(HDC *)(iVar1 + 0x18));
  FUN_00417acc(param_1[0x7c]);
  *in_FS_OFFSET = &stack0xffffffdc;
  FUN_00417fa4((int *)param_1[0x7c],*(int *)(iVar1 + 0x18));
  FUN_00417e44(param_1[0x7c]);
  FUN_00417e60(param_1[0x7c]);
  uVar2 = CONCAT31((int3)((uint)iVar1 >> 8),(*(byte *)(iVar1 + 0x10) & 1) != 0);
  (**(code **)(*param_1 + 0xb8))(param_1,*(undefined4 *)(iVar1 + 8),iVar1 + 0x1c);
  *in_FS_OFFSET = uVar2;
  FUN_00417fa4((int *)param_1[0x7c],0);
  FUN_00417e1c(param_1[0x7c]);
  RestoreDC(*(HDC *)(iVar1 + 0x18),nSavedDC);
  return;
}

