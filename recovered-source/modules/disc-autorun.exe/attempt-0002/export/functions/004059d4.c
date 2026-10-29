/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004059d4 FUN_004059d4
 * Signature and identifiers may be inferred. Body: 004059d4-00405a0e
 * Decompiler message: 
 */

void FUN_004059d4(undefined *param_1,undefined4 param_2)

{
  int iVar1;
  
  if (*(int *)(param_1 + 4) != 0xd7b0) {
    if (3 < *(int *)(param_1 + 4) - 0xd7b0U) {
      FUN_004027f4(0x66);
      return;
    }
    FUN_00405830(param_1);
  }
  *(undefined4 *)(param_1 + 4) = param_2;
  iVar1 = (**(code **)(param_1 + 0x18))(param_1);
  if (iVar1 != 0) {
    FUN_004027f4(iVar1);
  }
  return;
}

