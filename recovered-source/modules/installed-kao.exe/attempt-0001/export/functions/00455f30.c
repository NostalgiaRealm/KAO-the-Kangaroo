/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00455f30 FUN_00455f30
 * Signature and identifiers may be inferred. Body: 00455f30-00456384
 * Decompiler message: 
 */

void FUN_00455f30(int param_1)

{
  int iVar1;
  char cVar2;
  char cVar3;
  ushort uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 *puVar7;
  undefined1 *puVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  undefined2 uVar12;
  ushort uVar13;
  int iVar14;
  char *pcVar15;
  uint uVar16;
  int iVar17;
  int iVar18;
  char *pcVar19;
  char *pcVar20;
  int *piVar21;
  bool bVar22;
  char local_4c [4];
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10 [4];
  
  iVar17 = 0;
  iVar18 = 0;
  pcVar19 = *(char **)(param_1 + 0x5c);
  local_40 = 0;
  local_38 = 0;
  local_28 = 0;
  local_2c = 0;
  local_34 = 0;
  local_48 = 0;
  local_44 = 0;
  local_20 = 0;
  local_24 = 0;
  local_30 = 0;
  local_3c = 1;
  bVar22 = false;
  do {
    if (bVar22) {
      iVar14 = *(int *)(param_1 + 0x54);
    }
    else {
      iVar14 = *(int *)(param_1 + 0x50);
    }
    if (-1 < iVar14 + -1) {
      do {
        local_1c = iVar14;
        cVar2 = *pcVar19;
        pcVar20 = pcVar19 + 1;
        if (cVar2 < '\x01') {
          iVar14 = (int)-cVar2;
          iVar18 = iVar14 * 6 + 2;
          iVar17 = 1;
        }
        else {
          iVar14 = (int)cVar2;
          iVar17 = iVar14 + -2;
          iVar18 = iVar14 * 0x14 + -0x28;
        }
        iVar1 = iVar14 + -2;
        pcVar19 = pcVar19 + iVar14 * 4 + 2;
        if (*pcVar20 == -1) {
          if (local_3c == 2) {
            local_38 = local_38 + iVar18;
            local_2c = local_2c + iVar17;
            local_34 = local_34 + iVar1;
          }
          else {
            local_40 = local_40 + iVar18;
            local_28 = local_28 + iVar17;
            local_34 = local_34 + iVar1;
          }
        }
        else {
          if (local_3c == 2) {
            local_44 = local_44 + iVar18;
            local_24 = local_24 + iVar17;
          }
          else {
            local_48 = local_48 + iVar18;
            local_20 = local_20 + iVar17;
          }
          local_30 = local_30 + iVar1;
        }
        iVar14 = local_1c + -1;
      } while (local_1c + -1 != 0);
      local_1c = 0;
      iVar17 = local_40;
      iVar18 = local_44;
    }
    local_3c = local_3c + 1;
    bVar22 = local_3c == 2;
  } while (local_3c < 3);
  if (iVar17 != 0) {
    iVar17 = iVar17 + 4;
  }
  iVar14 = local_38;
  if (local_38 != 0) {
    iVar14 = local_38 + 4;
  }
  if (local_48 != 0) {
    local_48 = local_48 + 4;
  }
  if (iVar18 != 0) {
    iVar18 = iVar18 + 4;
  }
  iVar1 = iVar14 + iVar17;
  *(int *)(param_1 + 0xe8) = iVar1;
  *(uint *)(param_1 + 0xec) = (uint)(iVar14 != 0) + (uint)(iVar17 != 0);
  *(int *)(param_1 + 0xf0) = local_34;
  *(int *)(param_1 + 0xf4) = iVar18 + local_48;
  *(uint *)(param_1 + 0xf8) = (uint)(iVar18 != 0) + (uint)(local_48 != 0);
  *(int *)(param_1 + 0xfc) = local_30;
  local_14 = thunk_FUN_0049a380(iVar18 + local_48 + iVar1,0x23a,
                                s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  *(int *)(param_1 + 0x100) = local_14;
  local_10[0] = local_14 + iVar1;
  local_30 = 1;
  bVar22 = false;
  pcVar19 = *(char **)(param_1 + 0x5c);
  do {
    if (bVar22) {
      local_18 = *(int *)(param_1 + 0x54);
    }
    else {
      local_18 = *(int *)(param_1 + 0x50);
    }
    local_4c[0] = '\0';
    local_4c[1] = 0;
    if (local_30 == 2) {
      local_1c = local_2c;
      local_34 = local_24;
    }
    else {
      local_1c = local_28;
      local_34 = local_20;
    }
    pcVar20 = pcVar19;
    if (-1 < local_18 + -1) {
      do {
        cVar2 = *pcVar19;
        cVar3 = pcVar19[1];
        pcVar20 = pcVar19 + 2;
        if (cVar3 == -1) {
          pcVar15 = local_4c;
          piVar21 = &local_14;
        }
        else {
          pcVar15 = local_4c + 1;
          piVar21 = local_10;
        }
        if (*pcVar15 == '\0') {
          puVar7 = (undefined2 *)*piVar21;
          uVar4 = puVar7[1];
          uVar16 = (-(uint)(cVar3 != -1) & 2) << 1;
          puVar7[1] = (ushort)uVar16 | uVar4 & 0xfff9;
          iVar17 = local_1c;
          if (cVar3 != -1) {
            iVar17 = local_34;
          }
          uVar16 = uVar16 | uVar4 & 1 | iVar17 << 3;
          puVar7[1] = (byte)(local_30 == 2 ^ (byte)uVar16) & 1 ^ (ushort)uVar16;
          uVar5 = *(undefined2 *)(param_1 + 0x28);
          *piVar21 = (int)(puVar7 + 2);
          *puVar7 = uVar5;
          *pcVar15 = '\x01';
        }
        if (cVar2 < '\x01') {
          pcVar19 = (char *)*piVar21;
          pcVar19[1] = cVar3;
          *pcVar19 = -cVar2;
          *piVar21 = (int)(pcVar19 + 2);
          iVar17 = (int)-cVar2;
          if (0 < iVar17) {
            do {
              puVar7 = (undefined2 *)*piVar21;
              *puVar7 = *(undefined2 *)pcVar20;
              uVar4 = *(ushort *)(pcVar20 + 2);
              pcVar20 = pcVar20 + 4;
              *piVar21 = (int)(puVar7 + 3);
              puVar7[1] = uVar4 & 0xff;
              iVar17 = iVar17 + -1;
              puVar7[2] = uVar4 >> 8;
            } while (iVar17 != 0);
          }
        }
        else {
          uVar5 = *(undefined2 *)pcVar20;
          uVar4 = *(ushort *)(pcVar19 + 4);
          pcVar20 = pcVar19 + 10;
          if (2 < cVar2) {
            local_44 = cVar2 + -2;
            pcVar15 = pcVar20;
            uVar10 = *(ushort *)(pcVar19 + 8) & 0xff;
            uVar11 = *(ushort *)(pcVar19 + 8) >> 8;
            uVar12 = *(undefined2 *)(pcVar19 + 6);
            do {
              puVar8 = (undefined1 *)*piVar21;
              pcVar20 = pcVar15 + 4;
              puVar8[1] = cVar3;
              *puVar8 = 3;
              uVar6 = *(undefined2 *)pcVar15;
              uVar13 = *(ushort *)(pcVar15 + 2) >> 8;
              uVar9 = *(ushort *)(pcVar15 + 2) & 0xff;
              *(undefined2 *)(puVar8 + 2) = uVar5;
              *(ushort *)(puVar8 + 4) = uVar4 & 0xff;
              *(ushort *)(puVar8 + 6) = uVar4 >> 8;
              *(undefined2 *)(puVar8 + 8) = uVar12;
              *(ushort *)(puVar8 + 10) = uVar10;
              *(ushort *)(puVar8 + 0xc) = uVar11;
              *(undefined2 *)(puVar8 + 0xe) = uVar6;
              *(ushort *)(puVar8 + 0x10) = uVar9;
              *(ushort *)(puVar8 + 0x12) = uVar13;
              *piVar21 = (int)(puVar8 + 0x14);
              local_44 = local_44 + -1;
              pcVar15 = pcVar20;
              uVar10 = uVar9;
              uVar11 = uVar13;
              uVar12 = uVar6;
            } while (local_44 != 0);
          }
        }
        local_18 = local_18 + -1;
        pcVar19 = pcVar20;
      } while (local_18 != 0);
    }
    local_30 = local_30 + 1;
    bVar22 = local_30 == 2;
    pcVar19 = pcVar20;
  } while (local_30 < 3);
  return;
}

