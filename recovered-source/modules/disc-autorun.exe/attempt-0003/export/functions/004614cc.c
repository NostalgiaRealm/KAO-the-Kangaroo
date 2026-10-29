/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004614cc FUN_004614cc
 * Signature and identifiers may be inferred. Body: 004614cc-00461517
 * Decompiler message: 
 */

void FUN_004614cc(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x19e);
  if (*(int *)(param_1 + 0x13a) < 2) {
    if (*(uint *)(param_1 + 0x90) < *(int *)(param_1 + 0x132) - 1U) {
      *(undefined4 *)(iVar1 + 0x1c) = *(undefined4 *)(*(int *)(param_1 + 0x13e) + 0xc);
    }
    else {
      *(undefined4 *)(iVar1 + 0x1c) = *(undefined4 *)(*(int *)(param_1 + 0x13e) + 0x48);
    }
  }
  else {
    *(undefined4 *)(iVar1 + 0x1c) = 1;
  }
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(undefined4 *)(iVar1 + 0x18) = 0;
  return;
}

