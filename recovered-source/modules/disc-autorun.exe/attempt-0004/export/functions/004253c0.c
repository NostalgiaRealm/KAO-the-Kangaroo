/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004253c0 FUN_004253c0
 * Signature and identifiers may be inferred. Body: 004253c0-00425423
 * Decompiler message: 
 */

void FUN_004253c0(int *param_1,int *param_2)

{
  uint uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  FUN_00424ab0(param_1,param_2);
  uVar1 = FUN_00403020(param_1,extraout_EDX,extraout_ECX);
  param_2[1] = *(uint *)(&DAT_0047b664 + (uint)*(byte *)(param_1 + 0x83) * 4 + (uVar1 & 0x7f) * 0xc)
               | param_2[1] & ~*(uint *)(&DAT_0047b68c + (uint)*(byte *)((int)param_1 + 0x20e) * 4)
                 | 4 | *(uint *)(&DAT_0047b67c + (uint)*(byte *)((int)param_1 + 0x20d) * 4);
  return;
}

