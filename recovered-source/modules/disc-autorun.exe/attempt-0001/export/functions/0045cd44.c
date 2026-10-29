/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045cd44 FUN_0045cd44
 * Signature and identifiers may be inferred. Body: 0045cd44-0045cdae
 * Decompiler message: 
 */

undefined4 FUN_0045cd44(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  
  iVar2 = *(int *)(param_1 + 0x1ae);
  iVar3 = *(int *)(iVar2 + 0xc);
  if (iVar3 < 0) {
    iVar3 = iVar3 + 7;
  }
  piVar1 = (int *)(*(int *)(param_1 + 0x1aa) + 0x5c);
  *piVar1 = *piVar1 + (iVar3 >> 3);
  *(undefined4 *)(iVar2 + 0xc) = 0;
  iVar3 = (**(code **)(*(int *)(param_1 + 0x1aa) + 8))();
  if (iVar3 == 0) {
    return 0;
  }
  puVar4 = (undefined4 *)(iVar2 + 0x18);
  for (iVar3 = 0; iVar3 < *(int *)(param_1 + 0x13a); iVar3 = iVar3 + 1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  *(undefined4 *)(iVar2 + 0x14) = 0;
  *(undefined4 *)(iVar2 + 0x28) = *(undefined4 *)(param_1 + 0x110);
  *(undefined4 *)(iVar2 + 0x10) = 0;
  return 1;
}

