/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00419a8c FUN_00419a8c
 * Signature and identifiers may be inferred. Body: 00419a8c-00419b12
 * Decompiler message: 
 */

void FUN_00419a8c(undefined4 *param_1,uint *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_c;
  uint *local_8;
  
  local_c = 0;
  puStack_1c = (undefined1 *)0x419aa7;
  local_8 = param_2;
  FUN_00403f1c((int)param_2);
  puStack_20 = &LAB_00419b13;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = &stack0xfffffffc;
  FUN_00407f78((undefined *)local_8,&local_c);
  FUN_00403b80((int *)&local_8,local_c);
  iVar2 = param_1[2] + -1;
  uVar3 = iVar2 == 0;
  if (-1 < iVar2) {
    do {
      iVar1 = FUN_0040f860(param_1,iVar2);
      FUN_00403e78(*(uint **)(iVar1 + 4),local_8);
      if ((bool)uVar3) break;
      iVar2 = iVar2 + -1;
      uVar3 = iVar2 == -1;
    } while (!(bool)uVar3);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00419b1a;
  puStack_20 = (undefined1 *)0x419b12;
  FUN_00403b0c(&local_c,2);
  return;
}

