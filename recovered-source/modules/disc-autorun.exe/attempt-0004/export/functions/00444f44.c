/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444f44 gap_routine_00444f44
 * Signature and identifiers may be inferred. Body: 00444f44-00444f71
 * Decompiler message: 
 */

void gap_routine_00444f44(int param_1,char param_2)

{
  char cVar1;
  
  cVar1 = gap_routine_00444f36(param_1);
  if ((param_2 != cVar1) && (*(undefined4 *)(param_1 + 0x244) = 0, param_2 != '\0')) {
    *(undefined4 *)(param_1 + 0x244) = *(undefined4 *)(DAT_0047d7d4 + 0x34);
  }
  return;
}

