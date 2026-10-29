/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004683dc FUN_004683dc
 * Signature and identifiers may be inferred. Body: 004683dc-00468436
 * Decompiler message: 
 */

void FUN_004683dc(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0x141);
  (**(code **)(*(int *)(param_1 + 0x161) + 8))();
  iVar2 = *(int *)(iVar1 + 0x14);
  if (iVar2 == 0) {
    *(undefined4 *)(iVar1 + 0x14) = 2;
    if (*(int *)(param_1 + 0xb0) == 0) {
      *(int *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) + 1;
    }
  }
  else if (iVar2 == 1) {
    *(undefined4 *)(iVar1 + 0x14) = 2;
  }
  else if (iVar2 == 2) {
    if (*(int *)(param_1 + 0xb0) != 0) {
      *(undefined4 *)(iVar1 + 0x14) = 1;
    }
    *(int *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) + 1;
  }
  *(int *)(iVar1 + 0x18) = *(int *)(iVar1 + 0x18) + 1;
  return;
}

