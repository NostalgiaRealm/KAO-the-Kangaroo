/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00403d30 FUN_00403d30
 * Signature and identifiers may be inferred. Body: 00403d30-00403d3f
 * Decompiler message: 
 */

void FUN_00403d30(int *param_1,LPCWSTR param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  if (param_2 != (LPCWSTR)0x0) {
    uVar1 = *(uint *)(param_2 + -2) >> 1;
  }
  FUN_00403c00(param_1,param_2,uVar1);
  return;
}

