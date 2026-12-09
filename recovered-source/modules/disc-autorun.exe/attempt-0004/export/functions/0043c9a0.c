/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043c9a0 FUN_0043c9a0
 * Signature and identifiers may be inferred. Body: 0043c9a0-0043c9af
 * Decompiler message: 
 */

void FUN_0043c9a0(int *param_1,int param_2)

{
  if (param_2 != param_1[0xd]) {
    param_1[0xd] = param_2;
    (**(code **)(*param_1 + 0x38))(param_1,1);
  }
  return;
}

