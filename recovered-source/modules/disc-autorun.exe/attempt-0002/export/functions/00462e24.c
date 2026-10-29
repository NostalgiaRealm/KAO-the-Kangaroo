/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00462e24 FUN_00462e24
 * Signature and identifiers may be inferred. Body: 00462e24-00462ed6
 * Decompiler message: 
 */

void FUN_00462e24(int param_1,int param_2,undefined4 *param_3,undefined4 *param_4)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  int iVar5;
  undefined4 *local_14;
  int local_10;
  
  local_14 = (undefined4 *)*param_4;
  for (local_10 = 0; local_10 < *(int *)(param_1 + 0x12a); local_10 = local_10 + 1) {
    pbVar2 = (byte *)*local_14;
    bVar1 = *(byte *)*param_3;
    pbVar4 = (byte *)*param_3 + 1;
    *pbVar2 = bVar1;
    pbVar2[1] = (byte)((int)((uint)bVar1 * 3 + (uint)*pbVar4 + 2) >> 2);
    for (iVar5 = *(int *)(param_2 + 0x28) + -2; pbVar3 = pbVar2 + 2, iVar5 != 0; iVar5 = iVar5 + -1)
    {
      bVar1 = *pbVar4;
      *pbVar3 = (byte)((int)((uint)pbVar4[-1] + (uint)bVar1 * 3 + 1) >> 2);
      pbVar2[3] = (byte)((int)((uint)bVar1 * 3 + (uint)pbVar4[1] + 2) >> 2);
      pbVar4 = pbVar4 + 1;
      pbVar2 = pbVar3;
    }
    bVar1 = *pbVar4;
    *pbVar3 = (byte)((int)((uint)bVar1 * 3 + (uint)pbVar4[-1] + 1) >> 2);
    pbVar2[3] = bVar1;
    local_14 = local_14 + 1;
    param_3 = param_3 + 1;
  }
  return;
}

