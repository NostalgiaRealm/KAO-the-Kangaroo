/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00467704 FUN_00467704
 * Signature and identifiers may be inferred. Body: 00467704-00467747
 * Decompiler message: 
 */

void FUN_00467704(int *param_1,undefined1 param_2,undefined1 *param_3,uint param_4)

{
  if (param_4 < 0xfffe) {
    FUN_0046720c(param_1,param_2);
    FUN_0046722c(param_1,param_4 + 2);
    while (param_4 != 0) {
      FUN_004671dc(param_1,*param_3);
      param_3 = param_3 + 1;
      param_4 = param_4 - 1;
    }
  }
  return;
}

