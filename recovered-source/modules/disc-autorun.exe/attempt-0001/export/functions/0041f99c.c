/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041f99c FUN_0041f99c
 * Signature and identifiers may be inferred. Body: 0041f99c-0041f9ba
 * Decompiler message: 
 */

undefined4 FUN_0041f99c(int param_1)

{
  int *piVar1;
  
  if (*(int *)(param_1 + 4) == 0) {
    piVar1 = FUN_0041f310((int *)&PTR_FUN_0041f26c,'\x01',param_1);
    *(int **)(param_1 + 4) = piVar1;
  }
  return *(undefined4 *)(param_1 + 4);
}

