/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00405830 FUN_00405830
 * Signature and identifiers may be inferred. Body: 00405830-00405869
 * Decompiler message: 
 */

void FUN_00405830(undefined *param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 4) != 0xd7b1) {
    if (2 < *(int *)(param_1 + 4) - 0xd7b1U) {
      if (param_1 == &DAT_0047d04c) {
        return;
      }
      iVar1 = 0x67;
      goto LAB_00405855;
    }
    iVar1 = (**(code **)(param_1 + 0x1c))();
    if (iVar1 != 0) goto LAB_00405855;
  }
  iVar1 = (**(code **)(param_1 + 0x24))(param_1);
  if (iVar1 == 0) {
    return;
  }
LAB_00405855:
  FUN_004027f4(iVar1);
  return;
}

