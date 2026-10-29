/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00468ea8 FUN_00468ea8
 * Signature and identifiers may be inferred. Body: 00468ea8-00469137
 * Decompiler message: 
 */

void FUN_00468ea8(int param_1,undefined4 *param_2)

{
  undefined2 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  undefined2 *puVar9;
  uint uStack_3c;
  int local_38;
  uint uStack_34;
  uint uStack_30;
  int local_2c;
  undefined2 *puStack_24;
  undefined4 *local_20;
  int *piStack_1c;
  undefined4 *local_14;
  int *piStack_10;
  
  iVar2 = *(int *)(param_1 + 0x14d);
  uVar4 = *(int *)(param_1 + 0xe5) - 1;
  local_38 = 0;
  local_2c = *(int *)(param_1 + 0x3c);
  local_20 = (undefined4 *)(iVar2 + 0x40);
  local_14 = param_2;
  for (; local_38 < *(int *)(param_1 + 0x34); local_38 = local_38 + 1) {
    piStack_10 = (int *)(**(code **)(*(int *)(param_1 + 4) + 0x20))
                                  (param_1,*local_20,*(int *)(iVar2 + 8) * *(int *)(local_2c + 0xc),
                                   1,*(int *)(local_2c + 0xc));
    if (*(uint *)(iVar2 + 8) < uVar4) {
      uStack_30 = *(uint *)(local_2c + 0xc);
    }
    else {
      uStack_30 = *(uint *)(local_2c + 0x20) % *(uint *)(local_2c + 0xc);
      if (uStack_30 == 0) {
        uStack_30 = *(uint *)(local_2c + 0xc);
      }
    }
    uVar6 = *(uint *)(local_2c + 0x1c);
    uVar3 = *(uint *)(local_2c + 8);
    uVar8 = uVar6 % uVar3;
    if (0 < (int)uVar8) {
      uVar8 = uVar3 - uVar8;
    }
    uStack_34 = 0;
    piStack_1c = piStack_10;
    if (0 < (int)uStack_30) {
      do {
        iVar5 = *piStack_1c;
        (**(code **)(*(int *)(param_1 + 0x15d) + 4))
                  (param_1,local_2c,*local_14,uVar6,0,uStack_34 << 3,iVar5);
        if (0 < (int)uVar8) {
          puVar9 = (undefined2 *)(iVar5 + uVar6 * 0x80);
          FUN_004592ec();
          uVar1 = puVar9[-0x40];
          iVar5 = 0;
          if (0 < (int)uVar8) {
            do {
              *puVar9 = uVar1;
              iVar5 = iVar5 + 1;
              puVar9 = puVar9 + 0x40;
            } while (iVar5 < (int)uVar8);
          }
        }
        uStack_34 = uStack_34 + 1;
        piStack_1c = piStack_1c + 1;
      } while ((int)uStack_34 < (int)uStack_30);
    }
    if (*(uint *)(iVar2 + 8) == uVar4) {
      uVar6 = (uVar6 + uVar8) / uVar3;
      piStack_10 = piStack_10 + uStack_30;
      for (uStack_34 = uStack_30; (int)uStack_34 < *(int *)(local_2c + 0xc);
          uStack_34 = uStack_34 + 1) {
        puStack_24 = (undefined2 *)*piStack_10;
        iVar5 = piStack_10[-1];
        FUN_004592ec();
        uStack_3c = 0;
        if (uVar6 != 0) {
          do {
            iVar7 = 0;
            uVar1 = *(undefined2 *)(iVar5 + -0x80 + uVar3 * 0x80);
            puVar9 = puStack_24;
            if (0 < (int)uVar3) {
              do {
                *puVar9 = uVar1;
                iVar7 = iVar7 + 1;
                puVar9 = puVar9 + 0x40;
              } while (iVar7 < (int)uVar3);
            }
            puStack_24 = puStack_24 + uVar3 * 0x40;
            iVar5 = iVar5 + uVar3 * 0x80;
            uStack_3c = uStack_3c + 1;
          } while (uStack_3c < uVar6);
        }
        piStack_10 = piStack_10 + 1;
      }
    }
    local_20 = local_20 + 1;
    local_14 = local_14 + 1;
    local_2c = local_2c + 0x54;
  }
  FUN_00469138(param_1);
  return;
}

