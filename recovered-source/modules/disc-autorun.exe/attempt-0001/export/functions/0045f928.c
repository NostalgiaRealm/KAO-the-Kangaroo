/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045f928 FUN_0045f928
 * Signature and identifiers may be inferred. Body: 0045f928-0045f967
 * Decompiler message: 
 */

void FUN_0045f928(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  
  iVar1 = *(int *)(param_1 + 0x6c);
  puVar3 = (undefined4 *)(*(int *)(param_1 + 0x1be) + 0x44);
  for (iVar4 = 0; iVar4 < *(int *)(param_1 + 0x74); iVar4 = iVar4 + 1) {
    uVar2 = (**(code **)(*(int *)(param_1 + 4) + 4))(param_1,1,iVar1 * 2 + 4);
    *puVar3 = uVar2;
    puVar3 = puVar3 + 1;
  }
  return;
}

