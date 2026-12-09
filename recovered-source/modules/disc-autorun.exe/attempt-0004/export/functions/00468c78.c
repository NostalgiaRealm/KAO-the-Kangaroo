/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00468c78 FUN_00468c78
 * Signature and identifiers may be inferred. Body: 00468c78-00468ea6
 * Decompiler message: 
 */

undefined4 FUN_00468c78(int param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_20;
  int *local_18;
  undefined4 *local_10;
  
  iVar1 = *(int *)(param_1 + 0x14d);
  uVar7 = *(int *)(param_1 + 0xfd) - 1;
  iVar2 = *(int *)(param_1 + 0xe5);
  local_28 = *(int *)(iVar1 + 0x10);
  do {
    if (*(int *)(iVar1 + 0x14) <= local_28) {
      *(int *)(iVar1 + 8) = *(int *)(iVar1 + 8) + 1;
      FUN_00468b98(param_1);
      return 1;
    }
    for (uVar3 = *(uint *)(iVar1 + 0xc); uVar3 <= uVar7; uVar3 = uVar3 + 1) {
      local_34 = 0;
      local_18 = (int *)(param_1 + 0xed);
      local_10 = param_2;
      for (local_30 = 0; local_30 < *(int *)(param_1 + 0xe9); local_30 = local_30 + 1) {
        iVar6 = *local_18;
        if (uVar3 < uVar7) {
          iVar8 = *(int *)(iVar6 + 0x34);
        }
        else {
          iVar8 = *(int *)(iVar6 + 0x44);
        }
        iVar4 = *(int *)(iVar6 + 0x40);
        local_20 = local_28 << 3;
        for (local_2c = 0; local_2c < *(int *)(iVar6 + 0x38); local_2c = local_2c + 1) {
          if ((*(uint *)(iVar1 + 8) < iVar2 - 1U) || (local_28 + local_2c < *(int *)(iVar6 + 0x48)))
          {
            (**(code **)(*(int *)(param_1 + 0x15d) + 4))
                      (param_1,iVar6,*local_10,iVar8,uVar3 * iVar4,local_20,
                       *(undefined4 *)(iVar1 + 0x18 + local_34 * 4));
            if (iVar8 < *(int *)(iVar6 + 0x34)) {
              FUN_004592ec();
              for (iVar5 = iVar8; iVar5 < *(int *)(iVar6 + 0x34); iVar5 = iVar5 + 1) {
                **(undefined2 **)(iVar1 + 0x18 + (local_34 + iVar5) * 4) =
                     **(undefined2 **)(iVar1 + 0x14 + (local_34 + iVar5) * 4);
              }
            }
          }
          else {
            FUN_004592ec();
            for (iVar5 = 0; iVar5 < *(int *)(iVar6 + 0x34); iVar5 = iVar5 + 1) {
              **(undefined2 **)(iVar1 + 0x18 + (local_34 + iVar5) * 4) =
                   **(undefined2 **)(iVar1 + 0x14 + local_34 * 4);
            }
          }
          local_34 = local_34 + *(int *)(iVar6 + 0x34);
          local_20 = local_20 + 8;
        }
        local_10 = local_10 + 1;
        local_18 = local_18 + 1;
      }
      iVar6 = (**(code **)(*(int *)(param_1 + 0x161) + 4))(param_1,iVar1 + 0x18);
      if (iVar6 == 0) {
        *(int *)(iVar1 + 0x10) = local_28;
        *(uint *)(iVar1 + 0xc) = uVar3;
        return 0;
      }
    }
    *(undefined4 *)(iVar1 + 0xc) = 0;
    local_28 = local_28 + 1;
  } while( true );
}

