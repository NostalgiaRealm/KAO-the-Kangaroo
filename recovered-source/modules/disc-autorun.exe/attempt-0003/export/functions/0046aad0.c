/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046aad0 FUN_0046aad0
 * Signature and identifiers may be inferred. Body: 0046aad0-0046aafe
 * Decompiler message: 
 */

void FUN_0046aad0(int param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  
  puVar1 = *(undefined4 **)(*(int *)(param_1 + 0x20) + 0x14);
  iVar3 = (*(code *)puVar1[3])();
  if (iVar3 == 0) {
    piVar2 = *(int **)(param_1 + 0x20);
    *(undefined4 *)(*piVar2 + 0x14) = 0x16;
    (**(code **)*piVar2)();
  }
  *(undefined4 *)(param_1 + 0x10) = *puVar1;
  *(undefined4 *)(param_1 + 0x14) = puVar1[1];
  return;
}

