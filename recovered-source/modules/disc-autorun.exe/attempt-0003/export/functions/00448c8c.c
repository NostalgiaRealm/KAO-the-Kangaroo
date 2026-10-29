/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00448c8c FUN_00448c8c
 * Signature and identifiers may be inferred. Body: 00448c8c-00448cbb
 * Decompiler message: 
 */

void FUN_00448c8c(int param_1,int *param_2)

{
  while( true ) {
    if (param_1 == 0) {
      FUN_00403ae8(param_2);
      return;
    }
    if (*(int *)(param_1 + 0x70) != 0) break;
    param_1 = *(int *)(param_1 + 0x24);
  }
  FUN_00403b3c(param_2,*(undefined4 **)(param_1 + 0x70));
  return;
}

