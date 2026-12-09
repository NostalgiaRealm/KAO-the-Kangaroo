/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004442a4 reviewed_launcher_004442a4
 * Signature and identifiers may be inferred. Body: 004442a4-004442e1
 * Decompiler message: 
 */

void reviewed_launcher_004442a4(int param_1,int param_2,char *param_3,char *param_4)

{
  FUN_00414750(param_1,param_2,param_3,param_4);
  if (*(int *)(param_1 + 0x238) != 0) {
    (**(code **)(**(int **)(param_1 + 0x238) + 0x2c))
              (*(int **)(param_1 + 0x238),param_2,param_3,param_4);
  }
  return;
}

