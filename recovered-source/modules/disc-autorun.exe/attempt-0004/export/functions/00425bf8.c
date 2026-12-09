/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425bf8 reviewed_launcher_00425bf8
 * Signature and identifiers may be inferred. Body: 00425bf8-00425c4f
 * Decompiler message: 
 */

void reviewed_launcher_00425bf8(int *param_1,int *param_2)

{
  FUN_0042f458(param_1,param_2);
  FUN_0042f384(param_1,(int)param_2,"COMBOBOX");
  param_2[1] = param_2[1] | 0x200240U |
               *(uint *)(&DAT_0047b694 + (uint)*(byte *)((int)param_1 + 0x1fa) * 4) |
               *(uint *)(&DAT_0047b6b4 + (uint)*(byte *)((int)param_1 + 0x1f9) * 4) |
               *(uint *)(&DAT_0047b6a8 + (uint)*(byte *)(param_1 + 0x7e) * 4);
  return;
}

