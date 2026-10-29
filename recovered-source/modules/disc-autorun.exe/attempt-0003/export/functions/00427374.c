/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00427374 FUN_00427374
 * Signature and identifiers may be inferred. Body: 00427374-004273a6
 * Decompiler message: 
 */

void FUN_00427374(int *param_1,int param_2,undefined4 param_3)

{
  if (*(short *)(param_2 + 6) == 0) {
    (**(code **)(*param_1 + 0xb8))(param_1,1);
    return;
  }
  if (*(short *)(param_2 + 6) == 5) {
    FUN_00403020(param_1,param_2,param_3);
  }
  return;
}

