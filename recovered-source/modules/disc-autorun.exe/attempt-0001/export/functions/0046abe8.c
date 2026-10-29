/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046abe8 FUN_0046abe8
 * Signature and identifiers may be inferred. Body: 0046abe8-0046ac13
 * Decompiler message: 
 */

void FUN_0046abe8(int param_1,char *param_2,int param_3)

{
  if (*(int *)(param_1 + 0xc) == 0) {
    for (; param_3 != 0; param_3 = param_3 + -1) {
      FUN_0046ab00(param_1,(int)*param_2,1);
      param_2 = param_2 + 1;
    }
  }
  return;
}

