/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444ee8 gap_routine_00444ee8
 * Signature and identifiers may be inferred. Body: 00444ee8-00444f19
 * Decompiler message: 
 */

void gap_routine_00444ee8(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = FUN_00444ed4(param_1);
  if (((param_2 != iVar1) && ((param_2 == 0 || (0x23 < param_2)))) &&
     (((*(byte *)(param_1 + 0x20) & 1) == 0 || (*(int *)(param_1 + 0x244) != 0)))) {
    *(int *)(param_1 + 0x244) = param_2;
  }
  return;
}

