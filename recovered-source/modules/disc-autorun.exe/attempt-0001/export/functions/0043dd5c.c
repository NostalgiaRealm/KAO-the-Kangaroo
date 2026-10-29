/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043dd5c FUN_0043dd5c
 * Signature and identifiers may be inferred. Body: 0043dd5c-0043dd77
 * Decompiler message: 
 */

bool FUN_0043dd5c(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)FUN_0043dcbc(param_1);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x40))();
  }
  return piVar1 != (int *)0x0;
}

