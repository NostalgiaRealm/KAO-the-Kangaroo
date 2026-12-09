/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437000 gap_routine_00437000
 * Signature and identifiers may be inferred. Body: 00437000-0043702a
 * Decompiler message: 
 */

void gap_routine_00437000(int param_1,uint *param_2)

{
  undefined1 in_ZF;
  
  FUN_00403e78(param_2,*(uint **)(param_1 + 0x48));
  if (!(bool)in_ZF) {
    FUN_00403b3c((int *)(param_1 + 0x48),param_2);
    if (*(int **)(param_1 + 0x4c) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + 0x4c) + 0x30))();
    }
  }
  return;
}

