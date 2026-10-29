/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040f6e4 FUN_0040f6e4
 * Signature and identifiers may be inferred. Body: 0040f6e4-0040f703
 * Decompiler message: 
 */

void FUN_0040f6e4(int *param_1,char param_2)

{
  int *piVar1;
  char extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  (**(code **)(*piVar1 + 8))();
  if ('\0' < extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

