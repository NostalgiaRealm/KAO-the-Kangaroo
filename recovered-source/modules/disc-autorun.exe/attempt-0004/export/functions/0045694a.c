/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045694a gap_routine_0045694a
 * Signature and identifiers may be inferred. Body: 0045694a-00456992
 * Decompiler message: 
 */

void gap_routine_0045694a(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[0x7c]) {
    *(char *)(param_1 + 0x7c) = param_2;
    if ((*(ushort *)(param_1 + 8) & 0x41) == 0) {
      (**(code **)(*param_1 + 0x7c))(param_1,param_1[0xc],param_1[0xd],param_1[0xe],param_1[0xf]);
    }
    FUN_0042f944((int)param_1);
  }
  return;
}

