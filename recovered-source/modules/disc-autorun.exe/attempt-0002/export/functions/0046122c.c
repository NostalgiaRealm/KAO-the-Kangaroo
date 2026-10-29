/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046122c FUN_0046122c
 * Signature and identifiers may be inferred. Body: 0046122c-004612a2
 * Decompiler message: 
 */

void FUN_0046122c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = *(int *)(param_1 + 0x19a);
  if (*(int *)(iVar1 + 0x30) == 0) {
    iVar3 = (**(code **)(*(int *)(param_1 + 0x19e) + 0xc))(param_1,iVar1 + 8);
    if (iVar3 == 0) {
      return;
    }
    *(undefined4 *)(iVar1 + 0x30) = 1;
  }
  uVar2 = *(uint *)(param_1 + 0x12e);
  (**(code **)(*(int *)(param_1 + 0x1a2) + 4))
            (param_1,iVar1 + 8,iVar1 + 0x34,param_4,param_3,param_2,uVar2);
  if (uVar2 <= *(uint *)(iVar1 + 0x34)) {
    *(undefined4 *)(iVar1 + 0x30) = 0;
    *(undefined4 *)(iVar1 + 0x34) = 0;
  }
  return;
}

