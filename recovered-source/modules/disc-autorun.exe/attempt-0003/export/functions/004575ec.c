/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004575ec FUN_004575ec
 * Signature and identifiers may be inferred. Body: 004575ec-0045763e
 * Decompiler message: 
 */

void FUN_004575ec(int param_1,byte param_2,int param_3)

{
  undefined4 uStack_a8;
  undefined4 local_a4;
  ushort local_8e;
  int aiStack_8c [32];
  
  FUN_00457344(param_1,&uStack_a8);
  aiStack_8c[param_2] = param_3 * 0x14;
  local_a4 = 0x10;
  if ((short)local_8e < (short)(ushort)param_2) {
    local_8e = (ushort)param_2;
  }
  FUN_00457378(param_1,(int)&uStack_a8);
  return;
}

