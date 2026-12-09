/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046c130 FUN_0046c130
 * Signature and identifiers may be inferred. Body: 0046c130-0046c299
 * Decompiler message: 
 */

undefined4 FUN_0046c130(int *param_1,short *param_2,int param_3,uint *param_4,int param_5)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int *local_20;
  int local_1c;
  int local_18;
  uint local_14;
  
  local_14 = *param_2 - param_3;
  uVar4 = local_14;
  if ((int)local_14 < 0) {
    uVar4 = -local_14;
    local_14 = local_14 - 1;
  }
  local_18 = 0;
  for (; uVar4 != 0; uVar4 = (int)uVar4 >> 1) {
    local_18 = local_18 + 1;
  }
  iVar1 = FUN_0046c058(param_1,*(uint *)(param_5 + local_18 * 4),
                       (int)*(char *)(param_5 + 0x400 + local_18));
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else if ((local_18 == 0) || (iVar1 = FUN_0046c058(param_1,local_14,local_18), iVar1 != 0)) {
    local_1c = 1;
    local_20 = &DAT_0047bf9c;
    iVar1 = 0;
    do {
      local_14 = (uint)param_2[*local_20];
      if (local_14 == 0) {
        iVar1 = iVar1 + 1;
      }
      else {
        for (; 0xf < iVar1; iVar1 = iVar1 + -0x10) {
          iVar3 = FUN_0046c058(param_1,param_4[0xf0],(int)(char)param_4[0x13c]);
          if (iVar3 == 0) {
            return 0;
          }
        }
        uVar4 = local_14;
        if ((int)local_14 < 0) {
          uVar4 = -local_14;
          local_14 = local_14 - 1;
        }
        local_18 = 1;
        while (uVar4 = (int)uVar4 >> 1, uVar4 != 0) {
          local_18 = local_18 + 1;
        }
        iVar1 = iVar1 * 0x10 + local_18;
        iVar1 = FUN_0046c058(param_1,param_4[iVar1],(int)*(char *)((int)param_4 + iVar1 + 0x400));
        if (iVar1 == 0) {
          return 0;
        }
        iVar1 = FUN_0046c058(param_1,local_14,local_18);
        if (iVar1 == 0) {
          return 0;
        }
        iVar1 = 0;
      }
      local_1c = local_1c + 1;
      local_20 = local_20 + 1;
    } while (local_1c < 0x40);
    if ((iVar1 < 1) ||
       (iVar1 = FUN_0046c058(param_1,*param_4,(int)(char)param_4[0x100]), iVar1 != 0)) {
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

