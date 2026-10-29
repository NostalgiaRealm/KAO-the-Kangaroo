/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046c534 FUN_0046c534
 * Signature and identifiers may be inferred. Body: 0046c534-0046c5e3
 * Decompiler message: 
 */

undefined4 FUN_0046c534(int param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  int local_18;
  int *local_14;
  
  iVar1 = *(int *)(param_1 + 0x161);
  if (*(int *)(param_1 + 0xc0) != 0) {
    if (*(int *)(iVar1 + 0x24) == 0) {
      puVar3 = (undefined4 *)(iVar1 + 0x14);
      for (iVar4 = 0; iVar4 < *(int *)(param_1 + 0xe9); iVar4 = iVar4 + 1) {
        *puVar3 = 0;
        puVar3 = puVar3 + 1;
      }
      *(undefined4 *)(iVar1 + 0x24) = *(undefined4 *)(param_1 + 0xc0);
    }
    *(int *)(iVar1 + 0x24) = *(int *)(iVar1 + 0x24) + -1;
  }
  local_14 = (int *)(param_1 + 0x109);
  for (local_18 = 0; local_18 < *(int *)(param_1 + 0x105); local_18 = local_18 + 1) {
    iVar4 = *local_14;
    iVar2 = *(int *)(param_1 + 0xed + iVar4 * 4);
    FUN_0046c494((short *)*param_2,*(int *)(iVar1 + 0x14 + iVar4 * 4),
                 *(int *)(iVar1 + 0x4c + *(int *)(iVar2 + 0x14) * 4),
                 *(int **)(iVar1 + 0x5c + *(int *)(iVar2 + 0x18) * 4));
    *(int *)(iVar1 + 0x14 + iVar4 * 4) = (int)*(short *)*param_2;
    param_2 = param_2 + 1;
    local_14 = local_14 + 1;
  }
  return 1;
}

