/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004661c0 FUN_004661c0
 * Signature and identifiers may be inferred. Body: 004661c0-004661eb
 * Decompiler message: 
 */

void FUN_004661c0(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = 1;
  do {
    (**(code **)(*(int *)(param_1 + 4) + 0x24))(param_1,iVar2);
    iVar2 = iVar2 + -1;
  } while (0 < iVar2);
  uVar1 = 200;
  if (*(int *)(param_1 + 0xc) == 0) {
    uVar1 = 100;
  }
  *(undefined4 *)(param_1 + 0x10) = uVar1;
  return;
}

