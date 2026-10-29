/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004429d8 FUN_004429d8
 * Signature and identifiers may be inferred. Body: 004429d8-00442aee
 * Decompiler message: 
 */

void FUN_004429d8(int param_1)

{
  int iVar1;
  uint uVar2;
  
  *(undefined4 *)(param_1 + 0x14) = 0;
  if (*(char *)(param_1 + 0x1c) != '\0') {
    iVar1 = FUN_004422ec(param_1);
    iVar1 = *(int *)(param_1 + 0x10) - iVar1;
    *(int *)(param_1 + 0x14) = iVar1;
    if (iVar1 < 0) {
      *(undefined4 *)(param_1 + 0x14) = 0;
    }
  }
  FUN_004422ec(param_1);
  FUN_004428d0();
  *(undefined1 *)(param_1 + 0x44) = 0;
  FUN_00432394(*(int **)(param_1 + 4));
  (**(code **)PTR_DAT_0047cc80)();
  FUN_00442754(param_1,*(int *)(param_1 + 0xc));
  iVar1 = FUN_004422ec(param_1);
  uVar2 = (iVar1 * 9) / 10;
  *(short *)(param_1 + 10) = (short)uVar2;
  if (*(char *)(param_1 + 0x1f) != '\0') {
    *(short *)(param_1 + 8) = (short)((ulonglong)(uVar2 & 0xffff) / 10);
  }
  return;
}

