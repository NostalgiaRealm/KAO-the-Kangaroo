/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00427264 FUN_00427264
 * Signature and identifiers may be inferred. Body: 00427264-004272b0
 * Decompiler message: 
 */

void FUN_00427264(int *param_1,int *param_2)

{
  uint uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  FUN_0042f458(param_1,param_2);
  FUN_0042f384(param_1,(int)param_2,"BUTTON");
  uVar1 = FUN_00403020(param_1,extraout_EDX,extraout_ECX);
  param_2[1] = *(uint *)(&DAT_0047b6d4 + (uint)*(byte *)(param_1 + 0x7e) * 4 + (uVar1 & 0x7f) * 8) |
               param_2[1] | 4U;
  return;
}

