/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00445074 FUN_00445074
 * Signature and identifiers may be inferred. Body: 00445074-004453be
 * Decompiler message: 
 */

void FUN_00445074(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  int iVar9;
  int local_24;
  int local_1c;
  int local_18;
  int local_14;
  
  if ((*(char *)((int)param_1 + 0x219) != '\0') && (*(int *)(DAT_0047d7d0 + 0x38) != 0)) {
    local_24 = 0;
    if (*(char *)((int)param_1 + 0x219) == '\x02') {
      iVar1 = FUN_00444b24(*(int **)(DAT_0047d7d0 + 0x38));
      local_24 = *(int *)(iVar1 + 4);
    }
    else if ((*(char *)((int)param_1 + 0x219) == '\x03') && (*(int *)(DAT_0047d7d4 + 0x5c) != 0)) {
      iVar1 = FUN_00444b24(*(int **)(DAT_0047d7d4 + 0x5c));
      local_24 = *(int *)(iVar1 + 4);
    }
    else if (*(char *)((int)param_1 + 0x219) == '\x01') {
      iVar1 = FUN_004481c4(DAT_0047d7d4,0);
      local_24 = *(int *)(iVar1 + 4);
    }
    iVar1 = FUN_00444b24(param_1);
    iVar1 = *(int *)(iVar1 + 4);
    local_14 = FUN_004481d8(DAT_0047d7d4);
    if (-1 < local_14 + -1) {
      iVar9 = 0;
      do {
        iVar2 = FUN_004481c4(DAT_0047d7d4,iVar9);
        if ((*(int *)(iVar2 + 4) == local_24) && (local_24 != iVar1)) {
          iVar2 = FUN_004481d8(DAT_0047d7d4);
          if (-1 < iVar2 + -1) {
            local_1c = 0;
            do {
              iVar3 = FUN_004481c4(DAT_0047d7d4,local_1c);
              if (*(int *)(iVar3 + 4) == iVar1) {
                if ((char)param_1[0x86] == '\x04') {
                  iVar3 = param_1[0xf];
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  iVar4 = FUN_00447f38();
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  iVar5 = FUN_00447f14();
                  iVar6 = iVar5 - iVar3 >> 1;
                  if (iVar6 < 0) {
                    iVar6 = iVar6 + (uint)((iVar5 - iVar3 & 1U) != 0);
                  }
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  puVar7 = FUN_00447ef4();
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  iVar3 = FUN_00447f58();
                  iVar5 = iVar3 - param_1[0xe] >> 1;
                  if (iVar5 < 0) {
                    iVar5 = iVar5 + (uint)((iVar3 - param_1[0xe] & 1U) != 0);
                  }
                  (**(code **)(*param_1 + 0x7c))(param_1,puVar7 + iVar5,iVar4 + iVar6);
                }
                else if ((char)param_1[0x86] == '\x06') {
                  iVar3 = param_1[0xf];
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  iVar4 = FUN_00447f38();
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  iVar5 = FUN_00447f14();
                  iVar6 = iVar5 - iVar3 >> 1;
                  if (iVar6 < 0) {
                    iVar6 = iVar6 + (uint)((iVar5 - iVar3 & 1U) != 0);
                  }
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  puVar7 = FUN_00447ef4();
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  iVar3 = FUN_00447f58();
                  iVar5 = iVar3 - param_1[0xe] >> 1;
                  if (iVar5 < 0) {
                    iVar5 = iVar5 + (uint)((iVar3 - param_1[0xe] & 1U) != 0);
                  }
                  (**(code **)(*param_1 + 0x7c))(param_1,puVar7 + iVar5,iVar4 + iVar6);
                }
                else {
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  puVar7 = FUN_00447ef4();
                  iVar3 = param_1[0xc];
                  FUN_004481c4(DAT_0047d7d4,local_1c);
                  puVar8 = FUN_00447ef4();
                  puVar7 = puVar7 + (iVar3 - (int)puVar8);
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  puVar8 = FUN_00447ef4();
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  iVar3 = FUN_00447f58();
                  if ((int)(puVar8 + iVar3) < (int)(puVar7 + param_1[0xe])) {
                    FUN_004481c4(DAT_0047d7d4,iVar9);
                    puVar7 = FUN_00447ef4();
                    FUN_004481c4(DAT_0047d7d4,iVar9);
                    iVar3 = FUN_00447f58();
                    puVar7 = puVar7 + (iVar3 - param_1[0xe]);
                  }
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  local_18 = FUN_00447f38();
                  local_18 = local_18 + param_1[0xd];
                  FUN_004481c4(DAT_0047d7d4,local_1c);
                  iVar3 = FUN_00447f38();
                  local_18 = local_18 - iVar3;
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  iVar3 = FUN_00447f38();
                  FUN_004481c4(DAT_0047d7d4,iVar9);
                  iVar4 = FUN_00447f14();
                  if (iVar3 + iVar4 < local_18 + param_1[0xf]) {
                    FUN_004481c4(DAT_0047d7d4,iVar9);
                    iVar3 = FUN_00447f38();
                    FUN_004481c4(DAT_0047d7d4,iVar9);
                    iVar4 = FUN_00447f14();
                    local_18 = (iVar3 + iVar4) - param_1[0xf];
                  }
                  (**(code **)(*param_1 + 0x7c))(param_1,puVar7,local_18,param_1[0xf],param_1[0xe]);
                }
              }
              local_1c = local_1c + 1;
              iVar2 = iVar2 + -1;
            } while (iVar2 != 0);
          }
        }
        iVar9 = iVar9 + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
  }
  return;
}

