/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444b9e gap_routine_00444b9e
 * Signature and identifiers may be inferred. Body: 00444b9e-00444bc4
 * Decompiler message: 
 */

undefined4 gap_routine_00444b9e(int param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = FUN_00444b98(param_1);
  if ((char)uVar1 != '\0') {
    iVar2 = FUN_0041da9c(*(int *)(param_1 + 0x228));
    if (iVar2 != 0) {
      return 1;
    }
  }
  return 0;
}

