/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00426c54 FUN_00426c54
 * Signature and identifiers may be inferred. Body: 00426c54-00426c85
 * Decompiler message: 
 */

void FUN_00426c54(int *param_1,int *param_2)

{
  FUN_0042f458(param_1,param_2);
  FUN_0042f384(param_1,(int)param_2,"BUTTON");
  param_2[1] = param_2[1] | *(uint *)(&DAT_0047b6bc + (uint)*(byte *)(param_1 + 0x7e) * 4);
  return;
}

