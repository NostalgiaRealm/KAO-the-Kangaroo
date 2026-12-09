/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00432e96 gap_routine_00432e96
 * Signature and identifiers may be inferred. Body: 00432e96-00432eb7
 * Decompiler message: 
 */

undefined4 gap_routine_00432e96(int param_1)

{
  char cVar1;
  
  if (*(int **)(param_1 + 0x5c) != (int *)0x0) {
    cVar1 = (**(code **)(**(int **)(param_1 + 0x5c) + 0x2c))();
    if (cVar1 != '\0') {
      return 0;
    }
  }
  return 1;
}

