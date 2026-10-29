/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00417454 FUN_00417454
 * Signature and identifiers may be inferred. Body: 00417454-00417467
 * Decompiler message: 
 */

void FUN_00417454(int *param_1,undefined4 param_2,undefined4 param_3)

{
  if ((char)param_2 != (char)param_1[6]) {
    *(char *)(param_1 + 6) = (char)param_2;
    FUN_00403020(param_1,param_2,param_3);
  }
  return;
}

