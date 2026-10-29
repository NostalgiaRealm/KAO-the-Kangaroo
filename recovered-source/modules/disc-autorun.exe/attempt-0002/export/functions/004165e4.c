/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004165e4 FUN_004165e4
 * Signature and identifiers may be inferred. Body: 004165e4-00416680
 * Decompiler message: 
 */

void FUN_004165e4(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  int local_8;
  
  local_8 = 0;
  puStack_18 = (undefined1 *)0x4165fb;
  puVar1 = (undefined4 *)FUN_0040fc20(DAT_0047d6a4);
  puStack_1c = &LAB_00416681;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = &stack0xfffffffc;
  while (local_8 < (int)puVar1[2]) {
    iVar3 = FUN_0040f860(puVar1,local_8);
    FUN_00417acc(iVar3);
    local_8 = local_8 + 1;
    FUN_00417f44(iVar3);
  }
  FUN_00416578(DAT_0047d69c);
  FUN_00416578(DAT_0047d6a0);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00416688;
  if (-1 < local_8 + -1) {
    iVar3 = 0;
    do {
      puStack_1c = (undefined1 *)0x41666d;
      iVar2 = FUN_0040f860(puVar1,iVar3);
      puStack_1c = (undefined1 *)0x416672;
      FUN_00417e1c(iVar2);
      iVar3 = iVar3 + 1;
      local_8 = local_8 + -1;
    } while (local_8 != 0);
  }
  puStack_1c = (undefined1 *)0x416680;
  FUN_0040fc84(DAT_0047d6a4);
  return;
}

