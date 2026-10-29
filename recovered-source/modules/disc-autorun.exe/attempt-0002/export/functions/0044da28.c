/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044da28 FUN_0044da28
 * Signature and identifiers may be inferred. Body: 0044da28-0044da5c
 * Decompiler message: 
 */

void FUN_0044da28(int *param_1,int param_2)

{
  if (param_2 < 1) {
    param_2 = 1;
  }
  if (0x10 < param_2) {
    param_2 = 0x10;
  }
  if (param_2 != param_1[0x81]) {
    param_1[0x81] = param_2;
    FUN_0044d7a4(param_1);
    (**(code **)(*param_1 + 0x74))();
  }
  return;
}

