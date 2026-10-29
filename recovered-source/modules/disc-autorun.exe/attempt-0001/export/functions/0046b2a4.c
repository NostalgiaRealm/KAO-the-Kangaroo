/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046b2a4 FUN_0046b2a4
 * Signature and identifiers may be inferred. Body: 0046b2a4-0046b2dd
 * Decompiler message: 
 */

void FUN_0046b2a4(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = *(int *)(param_1 + 0x161);
  *(undefined4 *)(iVar1 + 0x10) = **(undefined4 **)(param_1 + 0x14);
  *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(*(int *)(param_1 + 0x14) + 4);
  FUN_0046ac14(iVar1);
  FUN_0046ab9c(iVar1);
  puVar2 = *(undefined4 **)(param_1 + 0x14);
  *puVar2 = *(undefined4 *)(iVar1 + 0x10);
  puVar2[1] = *(undefined4 *)(iVar1 + 0x14);
  return;
}

