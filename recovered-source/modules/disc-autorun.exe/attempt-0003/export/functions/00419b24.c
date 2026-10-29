/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00419b24 FUN_00419b24
 * Signature and identifiers may be inferred. Body: 00419b24-00419ba1
 * Decompiler message: 
 */

void FUN_00419b24(undefined4 *param_1,uint *param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStack_124;
  undefined1 *puStack_120;
  undefined1 *puStack_11c;
  byte local_10c [256];
  uint *local_c;
  uint *local_8;
  
  puStack_11c = &stack0xfffffffc;
  local_c = (uint *)0x0;
  puStack_120 = &LAB_00419ba2;
  uStack_124 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_124;
  iVar2 = param_1[2] + -1;
  uVar3 = iVar2 == 0;
  local_8 = param_2;
  if (-1 < iVar2) {
    do {
      piVar1 = (int *)FUN_0040f860(param_1,iVar2);
      FUN_00402d90(*piVar1,local_10c);
      FUN_00403d0c((int *)&local_c,local_10c);
      FUN_00403e78(local_c,local_8);
      if ((bool)uVar3) break;
      iVar2 = iVar2 + -1;
      uVar3 = iVar2 == -1;
    } while (!(bool)uVar3);
  }
  *in_FS_OFFSET = uStack_124;
  puStack_11c = &LAB_00419ba9;
  puStack_120 = (undefined1 *)0x419ba1;
  FUN_00403ae8((int *)&local_c);
  return;
}

