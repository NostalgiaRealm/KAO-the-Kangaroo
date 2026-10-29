/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004554f0 reviewed_launcher_004554f0
 * Signature and identifiers may be inferred. Body: 004554f0-00455516
 * Decompiler message: 
 */

void reviewed_launcher_004554f0(int *param_1,undefined4 *param_2)

{
  FUN_00431ac0((int)param_1,(int)param_2);
  if ((*(byte *)(param_1 + 8) & 1) == 0) {
    *param_2 = 0x15;
    (**(code **)(*param_1 + -0x10))(param_1,param_2);
  }
  return;
}

