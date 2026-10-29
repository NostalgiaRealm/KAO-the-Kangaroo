/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043d464 FUN_0043d464
 * Signature and identifiers may be inferred. Body: 0043d464-0043d896;0043d89e-0043d8d5
 * Decompiler message: 
 */

void FUN_0043d464(int param_1,char param_2)

{
  char cVar1;
  bool bVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  uint uVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  PCNZCH pCVar13;
  int iVar14;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int *in_FS_OFFSET;
  undefined1 uVar15;
  int local_44;
  byte *local_40;
  undefined4 *local_3c;
  byte *local_38;
  undefined1 *puVar16;
  int local_30;
  undefined4 *local_2c;
  undefined1 *local_28;
  int *local_24;
  undefined4 uStack_20;
  undefined1 *local_1c;
  int local_8;
  
  local_1c = &stack0xfffffffc;
  iVar14 = 8;
  do {
    local_8 = 0;
    iVar14 = iVar14 + -1;
  } while (iVar14 != 0);
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  uStack_20 = &LAB_0043d8d6;
  puVar16 = &stack0xfffffffc;
  if (param_2 == '\0') {
    if ((*(byte *)(param_1 + 0x20) & 0x10) == 0) {
      local_28 = (undefined1 *)0x43d4a1;
      cVar1 = FUN_0043da80(param_1);
      puVar16 = local_1c;
      if (cVar1 != '\0') goto LAB_0043d4a9;
    }
    *in_FS_OFFSET = (int)local_24;
    local_1c = &LAB_0043d8dd;
    uStack_20 = (undefined1 *)0x43d8b8;
    FUN_00403b0c(&local_44,4);
    uStack_20 = (undefined1 *)0x43d8c5;
    FUN_00403b0c(&local_30,3);
    uStack_20 = (undefined1 *)0x43d8cd;
    FUN_00403ae8((int *)&local_1c);
    uStack_20 = (undefined1 *)0x43d8d5;
    FUN_00403ae8(&local_8);
    return;
  }
LAB_0043d4a9:
  local_1c = puVar16;
  local_28 = (undefined1 *)0x43d4b7;
  FUN_00403b80(&local_8,(int)PTR_s_1234567890ABCDEFGHIJKLMNOPQRSTUV_0047b830);
  local_28 = (undefined1 *)0x43d4c3;
  piVar3 = (int *)FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',extraout_ECX);
  local_28 = (undefined1 *)0x43d4d2;
  piVar4 = (int *)FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',extraout_ECX_00);
  local_28 = (undefined1 *)0x43d4e1;
  local_24 = (int *)FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',extraout_ECX_01);
  local_28 = (undefined1 *)0x43d4f0;
  piVar5 = (int *)FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',extraout_ECX_02);
  local_2c = (undefined4 *)&LAB_0043d897;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_30;
  local_28 = &stack0xfffffffc;
  iVar14 = FUN_0043c948(param_1);
  if (-1 < iVar14 + -1) {
    iVar14 = 0;
    do {
      puVar16 = (undefined1 *)0x43d525;
      iVar6 = FUN_0043c958(param_1,iVar14);
      uVar15 = *(char *)(iVar6 + 0x32) == '\0';
      if (!(bool)uVar15) {
        iVar6 = FUN_0043c958(param_1,iVar14);
        puVar16 = (undefined1 *)0x43d545;
        FUN_00403e78(*(uint **)(iVar6 + 0x24),(uint *)&DAT_0043d8f0);
        if (!(bool)uVar15) {
          puVar16 = (undefined1 *)0x43d554;
          iVar6 = FUN_0043c958(param_1,iVar14);
          if (*(int *)(iVar6 + 0x24) != 0) {
            iVar6 = FUN_0043c958(param_1,iVar14);
            FUN_0043f274(*(int *)(iVar6 + 0x24),(int *)&local_38);
            FUN_00407ea4(local_38,(int *)&local_28);
            if (local_28 == (undefined *)0x0) {
              puVar16 = (undefined1 *)FUN_0043c958(param_1,iVar14);
              local_38 = (byte *)0x43d596;
              iVar6 = FUN_0043c958(param_1,iVar14);
              local_38 = (byte *)0x43d5a3;
              FUN_004107dc(local_24,0,*(undefined4 *)(iVar6 + 0x24),puVar16);
            }
            else {
              puVar16 = (undefined1 *)0x43d5b3;
              pCVar13 = FUN_0040bb24(local_28,PTR_s_1234567890ABCDEFGHIJKLMNOPQRSTUV_0047b830);
              if (pCVar13 != (PCNZCH)0x0) {
                local_38 = (byte *)0x43d5c0;
                puVar16 = &stack0xfffffffc;
                bVar2 = FUN_0043d250(local_28,extraout_EDX,extraout_ECX_03,(int)&stack0xfffffffc);
                if (!bVar2) {
                  iVar6 = FUN_0043c958(param_1,iVar14);
                  piVar7 = (int *)(iVar6 + 0x24);
                  local_38 = (byte *)0x43d5db;
                  iVar6 = FUN_0043c958(param_1,iVar14);
                  local_38 = (byte *)0x43d5e6;
                  FUN_0043f1dc(*(undefined4 **)(iVar6 + 0x24),(int *)&local_3c);
                  FUN_00403b3c(piVar7,local_3c);
                  puVar16 = (undefined1 *)FUN_0043c958(param_1,iVar14);
                  local_38 = (byte *)0x43d602;
                  iVar6 = FUN_0043c958(param_1,iVar14);
                  local_38 = (byte *)0x43d60f;
                  FUN_004107dc(local_24,0,*(undefined4 *)(iVar6 + 0x24),puVar16);
                }
              }
            }
          }
        }
      }
      iVar14 = iVar14 + 1;
    } while (puVar16 != (undefined1 *)0x1);
  }
  FUN_00403b80(&local_30,local_8);
  iVar14 = (**(code **)(*local_24 + 0x14))();
  if (-1 < iVar14 + -1) {
    do {
      FUN_00403b80(&local_8,local_30);
      (**(code **)(*piVar4 + 8))(piVar4,local_24);
      (**(code **)(*piVar3 + 0x40))();
      iVar14 = (**(code **)(*piVar4 + 0x14))();
      iVar14 = iVar14 + -1;
      if (-1 < iVar14) {
        do {
          (**(code **)(*piVar4 + 0xc))(piVar4,iVar14,&local_2c);
          for (iVar6 = 1; iVar10 = FUN_00403d68((int)local_2c), iVar6 <= iVar10; iVar6 = iVar6 + 1)
          {
            uVar8 = (uint)*(byte *)((int)local_2c + iVar6 + -1);
            if (((byte)PTR_DAT_0047cdd0[(int)uVar8 >> 3] >> (uVar8 & 7) & 1) == 0) {
              local_38 = (byte *)0x43d6af;
              FUN_00403f70((int)local_2c,iVar6,1,(int *)&local_40);
              FUN_00407ea4(local_40,(int *)&local_28);
              local_38 = (byte *)0x43d6c3;
              bVar2 = FUN_0043d250(local_28,extraout_EDX_00,extraout_ECX_04,(int)&stack0xfffffffc);
              if (bVar2) {
                if (PTR_DAT_0047cde8[8] == '\0') {
                  FUN_00403ff8((undefined4 *)&LAB_0043d8fc,(int *)&local_2c,iVar6);
                }
                else {
                  FUN_0043d304((int *)&local_2c,local_28,iVar6);
                }
                uVar9 = (**(code **)(*piVar4 + 0x18))(piVar4,iVar14);
                (**(code **)(*piVar3 + 0x38))(piVar3,local_2c,uVar9);
                (**(code **)(*piVar4 + 0x44))(piVar4,iVar14);
                break;
              }
            }
            else {
              iVar6 = iVar6 + 1;
            }
          }
          iVar14 = iVar14 + -1;
        } while (iVar14 != -1);
      }
      iVar14 = (**(code **)(*piVar3 + 0x14))();
      if (0 < iVar14) {
        local_38 = (byte *)0x43d742;
        FUN_0043d280();
      }
      iVar14 = (**(code **)(*piVar4 + 0x14))();
      if (iVar14 < 1) break;
      iVar6 = 0x43d757;
      iVar14 = (**(code **)(*piVar4 + 0x14))();
      if (-1 < iVar14 + -1) {
        iVar10 = 0;
        do {
          iVar6 = (**(code **)(*piVar4 + 0x18))(piVar4,iVar10);
          iVar11 = FUN_004107a8(local_24,iVar6);
          iVar12 = (**(code **)(*local_24 + 0x14))();
          iVar6 = 0x43d78c;
          (**(code **)(*local_24 + 0x60))(local_24,iVar11,iVar12 + -1);
          iVar10 = iVar10 + 1;
          iVar14 = iVar14 + -1;
        } while (iVar14 != 0);
      }
    } while (iVar6 != 1);
  }
  local_38 = (byte *)0x43d7a5;
  FUN_0043d280();
  iVar14 = (**(code **)(*piVar5 + 0x14))();
  uStack_20 = (undefined1 *)CONCAT13(0 < iVar14,(undefined3)uStack_20);
  iVar14 = (**(code **)(*piVar5 + 0x14))();
  if (-1 < iVar14 + -1) {
    iVar14 = 0;
    do {
      (**(code **)(*piVar5 + 0xc))(piVar5,iVar14,&local_2c);
      if ((((PTR_DAT_0047cde8[8] != '\0') &&
           (pCVar13 = FUN_0040bb24(&LAB_0043d8fc,(undefined *)local_2c), pCVar13 == (PCNZCH)0x0)) &&
          (local_1c != (undefined1 *)0x0)) &&
         (pCVar13 = FUN_0040bb24(&LAB_0043d8fc,(undefined *)local_2c), pCVar13 == (PCNZCH)0x0)) {
        piVar7 = &local_44;
        local_38 = (byte *)0x43d817;
        iVar6 = FUN_00403d68((int)local_1c);
        local_38 = (byte *)0x43d826;
        FUN_00403f70((int)local_1c,iVar6,1,piVar7);
        FUN_0043d304((int *)&local_2c,local_44,0);
        iVar6 = FUN_00403d68((int)local_1c);
        FUN_00403fb0((int *)&local_1c,iVar6,1);
      }
      iVar6 = (**(code **)(*piVar5 + 0x18))(piVar5,iVar14);
      iVar10 = 0x43d85f;
      FUN_00403b3c((int *)(iVar6 + 0x24),local_2c);
      iVar14 = iVar14 + 1;
    } while (iVar10 != 1);
  }
  *in_FS_OFFSET = local_30;
  local_28 = (undefined1 *)0x43d89e;
  local_2c = (undefined4 *)0x43d87e;
  FUN_00402e44(piVar5);
  local_2c = (undefined4 *)0x43d886;
  FUN_00402e44(local_24);
  local_2c = (undefined4 *)0x43d88e;
  FUN_00402e44(piVar4);
  local_2c = (undefined4 *)0x43d896;
  FUN_00402e44(piVar3);
  return;
}

