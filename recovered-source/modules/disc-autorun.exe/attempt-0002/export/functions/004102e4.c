/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004102e4 FUN_004102e4
 * Signature and identifiers may be inferred. Body: 004102e4-004102f4
 * Decompiler message: 
 */

void FUN_004102e4(int *param_1)

{
  param_1[1] = param_1[1] + -1;
  if (param_1[1] == 0) {
    (**(code **)(*param_1 + 0x30))(param_1,0);
  }
  return;
}

