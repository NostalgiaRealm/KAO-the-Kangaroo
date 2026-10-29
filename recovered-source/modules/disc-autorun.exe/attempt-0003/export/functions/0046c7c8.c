/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046c7c8 FUN_0046c7c8
 * Signature and identifiers may be inferred. Body: 0046c7c8-0046c89c
 * Decompiler message: 
 */

void FUN_0046c7c8(int *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_38;
  int *local_34;
  int local_30 [4];
  int local_20 [4];
  
  iVar2 = *(int *)((int)param_1 + 0x161);
  FUN_004592ec();
  FUN_004592ec();
  local_34 = (int *)((int)param_1 + 0xed);
  for (local_38 = 0; local_38 < *(int *)((int)param_1 + 0xe9); local_38 = local_38 + 1) {
    iVar5 = *(int *)(*local_34 + 0x14);
    iVar3 = *(int *)(*local_34 + 0x18);
    if (local_30[iVar5] == 0) {
      piVar1 = param_1 + iVar5 + 0x14;
      if (*piVar1 == 0) {
        iVar4 = FUN_00466224((int)param_1);
        *piVar1 = iVar4;
      }
      FUN_0046c5e4(param_1,*piVar1,*(int **)(iVar2 + 0x4c + iVar5 * 4));
      local_30[iVar5] = 1;
    }
    if (local_20[iVar3] == 0) {
      piVar1 = param_1 + iVar3 + 0x18;
      if (*piVar1 == 0) {
        iVar5 = FUN_00466224((int)param_1);
        *piVar1 = iVar5;
      }
      FUN_0046c5e4(param_1,*piVar1,*(int **)(iVar2 + 0x5c + iVar3 * 4));
      local_20[iVar3] = 1;
    }
    local_34 = local_34 + 1;
  }
  return;
}

