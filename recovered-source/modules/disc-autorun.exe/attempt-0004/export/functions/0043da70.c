/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043da70 gap_routine_0043da70
 * Signature and identifiers may be inferred. Body: 0043da70-0043da7f
 * Decompiler message: 
 */

void gap_routine_0043da70(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[0xc]) {
    *(char *)(param_1 + 0xc) = param_2;
    (**(code **)(*param_1 + 0x38))(param_1,1);
  }
  return;
}

