/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041b498 FUN_0041b498
 * Signature and identifiers may be inferred. Body: 0041b498-0041b4b6
 * Decompiler message: 
 */

void FUN_0041b498(int *param_1)

{
  if ((param_1 != (int *)0x0) && (param_1[1] = param_1[1] + -1, param_1[1] == 0)) {
    (**(code **)*param_1)();
    FUN_00402e44(param_1);
  }
  return;
}

