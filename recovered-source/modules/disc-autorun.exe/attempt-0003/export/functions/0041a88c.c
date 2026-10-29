/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041a88c FUN_0041a88c
 * Signature and identifiers may be inferred. Body: 0041a88c-0041a94b
 * Decompiler message: 
 */

void FUN_0041a88c(int param_1,int *param_2)

{
  int iVar1;
  HENHMETAFILE pHVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c [6];
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  UINT local_3c;
  BYTE *local_8;
  
  puStack_7c = (undefined1 *)0x41a8a0;
  FUN_0041a7f8(param_1);
  puStack_7c = (undefined1 *)0x41a8af;
  FUN_004113d4(param_2,local_6c,100);
  if (local_44 != 0x464d4520) {
    puStack_7c = (undefined1 *)0x41a8bd;
    FUN_00418214();
  }
  puStack_7c = (undefined1 *)0x41a8c5;
  local_8 = (BYTE *)FUN_00402704(local_3c);
  iVar1 = *(int *)(param_1 + 0x20);
  puStack_80 = &LAB_0041a94c;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  puStack_7c = &stack0xfffffffc;
  FUN_00402844(local_6c,(undefined4 *)local_8,100);
  FUN_004113d4(param_2,local_8 + 100,local_3c - 100);
  pHVar2 = SetEnhMetaFileBits(local_3c,local_8);
  *(HENHMETAFILE *)(iVar1 + 8) = pHVar2;
  if (pHVar2 == (HENHMETAFILE)0x0) {
    FUN_00418214();
  }
  *(undefined2 *)(iVar1 + 0x18) = 0;
  *(int *)(iVar1 + 0xc) = local_4c - local_54;
  *(int *)(iVar1 + 0x10) = local_48 - local_50;
  *(undefined1 *)(param_1 + 0x24) = 1;
  *in_FS_OFFSET = uStack_84;
  puStack_7c = &LAB_0041a953;
  puStack_80 = (undefined1 *)0x41a94b;
  FUN_0040271c((int)local_8);
  return;
}

