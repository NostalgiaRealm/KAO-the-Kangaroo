/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046ac14 FUN_0046ac14
 * Signature and identifiers may be inferred. Body: 0046ac14-0046ac60
 * Decompiler message: 
 */

void FUN_0046ac14(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0x38);
  if (iVar1 != 0) {
    iVar2 = 0;
    while (iVar1 = iVar1 >> 1, iVar1 != 0) {
      iVar2 = iVar2 + 1;
    }
    FUN_0046abbc(param_1,*(int *)(param_1 + 0x34),iVar2 << 4);
    if (iVar2 != 0) {
      FUN_0046ab00(param_1,*(uint *)(param_1 + 0x38),iVar2);
    }
    *(undefined4 *)(param_1 + 0x38) = 0;
    FUN_0046abe8(param_1,*(char **)(param_1 + 0x40),*(int *)(param_1 + 0x3c));
    *(undefined4 *)(param_1 + 0x3c) = 0;
  }
  return;
}

