/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046ac64 FUN_0046ac64
 * Signature and identifiers may be inferred. Body: 0046ac64-0046ace1
 * Decompiler message: 
 */

void FUN_0046ac64(int param_1,char param_2)

{
  int *piVar1;
  undefined1 *puVar2;
  char *pcVar3;
  undefined4 *puVar4;
  int iVar5;
  
  FUN_0046ac14(param_1);
  if (*(int *)(param_1 + 0xc) == 0) {
    FUN_0046ab9c(param_1);
    puVar2 = *(undefined1 **)(param_1 + 0x10);
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
    *puVar2 = 0xff;
    piVar1 = (int *)(param_1 + 0x14);
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      FUN_0046aad0(param_1);
    }
    pcVar3 = *(char **)(param_1 + 0x10);
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
    *pcVar3 = param_2 + -0x30;
    piVar1 = (int *)(param_1 + 0x14);
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      FUN_0046aad0(param_1);
    }
  }
  if (*(int *)(*(int *)(param_1 + 0x20) + 0x131) == 0) {
    puVar4 = (undefined4 *)(param_1 + 0x24);
    for (iVar5 = 0; iVar5 < *(int *)(*(int *)(param_1 + 0x20) + 0xe9); iVar5 = iVar5 + 1) {
      *puVar4 = 0;
      puVar4 = puVar4 + 1;
    }
    return;
  }
  *(undefined4 *)(param_1 + 0x38) = 0;
  *(undefined4 *)(param_1 + 0x3c) = 0;
  return;
}

