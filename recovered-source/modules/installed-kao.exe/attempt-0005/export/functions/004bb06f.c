/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bb06f FUN_004bb06f
 * Signature and identifiers may be inferred. Body: 004bb06f-004bb39d
 * Decompiler message: 
 */

undefined4 FUN_004bb06f(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  uint *puVar7;
  uint *puVar8;
  uint *puVar9;
  int *piVar10;
  bool bVar11;
  int local_140 [64];
  uint *local_40;
  uint *local_3c;
  uint *local_38;
  int local_34;
  uint local_30;
  uint *local_2c;
  uint local_28;
  int local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  int local_14;
  uint *local_10;
  int local_c;
  int *local_8;
  
  iVar1 = CallDLL(DAT_00648110,DAT_0064810c * 0x14);
  if (iVar1 == 0) {
    local_24 = 0;
    puVar7 = DAT_00648110;
    if (0 < DAT_0064810c) {
      do {
        uVar4 = puVar7[4];
        local_3c = puVar7;
        iVar1 = CallDLL(uVar4,0x41c4);
        if (iVar1 != 0) {
          return 0xfffffffe;
        }
        local_10 = (uint *)puVar7[3];
        local_30 = 0;
        local_2c = (uint *)(uVar4 + 0x144);
        local_18 = puVar7[2];
        puVar8 = (uint *)(uVar4 + 0xc4);
        local_1c = 0;
        local_34 = 0;
        do {
          local_28 = 0;
          local_20 = 0;
          local_8 = (int *)0x0;
          bVar11 = -1 < (int)local_18;
          piVar10 = local_140;
          local_40 = puVar8;
          for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
            *piVar10 = 0;
            piVar10 = piVar10 + 1;
          }
          if (bVar11) {
            iVar1 = CallDLL(local_10,0x8000);
            if (iVar1 != 0) {
              return 0xfffffffc;
            }
            iVar1 = 0;
            puVar7 = local_10 + 0x3ff;
            do {
              puVar8 = puVar7 + -0x3fc;
              if ((puVar7[-0x3fd] != 0xffffffff) || (*puVar7 != 0xffffffff)) {
                return 0xfffffffb;
              }
              do {
                uVar4 = *puVar8;
                if ((uVar4 & 1) == 0) {
                  iVar3 = ((int)uVar4 >> 4) + -1;
                  if (0x3f < iVar3) {
                    iVar3 = 0x3f;
                  }
                  local_140[iVar3] = local_140[iVar3] + 1;
                  uVar5 = uVar4;
                }
                else {
                  if (0x400 < (int)(uVar4 - 1)) {
                    return 0xfffffffa;
                  }
                  local_8 = (int *)((int)local_8 + 1);
                  uVar5 = uVar4 - 1;
                }
                if ((((int)uVar5 < 0x10) || ((uVar5 & 0xf) != 0)) || (0xff0 < (int)uVar5)) {
                  return 0xfffffff9;
                }
                puVar9 = (uint *)((uVar5 - 4) + (int)puVar8);
                puVar8 = (uint *)(uVar5 + (int)puVar8);
                if (*puVar9 != uVar4) {
                  return 0xfffffff8;
                }
              } while (puVar8 < puVar7);
              if (puVar8 != puVar7) {
                return 0xfffffff8;
              }
              puVar7 = puVar7 + 0x400;
              iVar1 = iVar1 + 1;
            } while (iVar1 < 8);
            if ((int *)*local_2c != local_8) {
              return 0xfffffff7;
            }
            local_c = 0;
            local_8 = local_140;
            puVar9 = local_2c;
            do {
              local_14 = 0;
              puVar7 = (uint *)puVar9[1];
              local_38 = puVar9;
              if ((uint *)puVar9[1] != puVar9) {
                do {
                  puVar8 = puVar7;
                  if (local_14 == *local_8) break;
                  if ((puVar8 < local_10) || (local_10 + 0x2000 <= puVar8)) {
                    return 0xfffffff6;
                  }
                  puVar6 = (uint *)(((uint)puVar8 & 0xfffff000) + 0xc);
                  puVar7 = (uint *)(((uint)puVar8 & 0xfffff000) + 0xffc);
                  if (puVar6 == puVar7) {
                    return 0xfffffff5;
                  }
                  do {
                    if (puVar6 == puVar8) break;
                    puVar6 = (uint *)((int)puVar6 + (*puVar6 & 0xfffffffe));
                  } while (puVar6 != puVar7);
                  if (puVar6 == puVar7) {
                    return 0xfffffff5;
                  }
                  iVar1 = ((int)*puVar8 >> 4) + -1;
                  if (0x3f < iVar1) {
                    iVar1 = 0x3f;
                  }
                  if (iVar1 != local_c) {
                    return 0xfffffff4;
                  }
                  if ((uint *)puVar8[2] != local_38) {
                    return 0xfffffff3;
                  }
                  local_14 = local_14 + 1;
                  puVar7 = (uint *)puVar8[1];
                  local_38 = puVar8;
                } while ((uint *)puVar8[1] != puVar9);
                if (local_14 != 0) {
                  if (local_c < 0x20) {
                    uVar4 = 0x80000000 >> ((byte)local_c & 0x1f);
                    local_28 = local_28 | uVar4;
                    local_30 = local_30 | uVar4;
                  }
                  else {
                    uVar4 = 0x80000000 >> ((byte)local_c - 0x20 & 0x1f);
                    local_20 = local_20 | uVar4;
                    local_1c = local_1c | uVar4;
                  }
                }
              }
              if (((uint *)local_38[1] != puVar9) || (local_14 != *local_8)) {
                return 0xfffffff2;
              }
              if ((uint *)puVar9[2] != local_38) {
                return 0xfffffff1;
              }
              local_c = local_c + 1;
              local_8 = local_8 + 1;
              puVar7 = local_3c;
              puVar8 = local_40;
              puVar9 = puVar9 + 2;
            } while (local_c < 0x40);
          }
          if ((local_28 != puVar8[-0x20]) || (local_20 != *puVar8)) {
            return 0xfffffff0;
          }
          local_10 = local_10 + 0x2000;
          local_2c = local_2c + 0x81;
          local_18 = local_18 << 1;
          local_34 = local_34 + 1;
          puVar8 = puVar8 + 1;
        } while (local_34 < 0x20);
        if ((local_30 != *puVar7) || (local_1c != puVar7[1])) {
          return 0xffffffef;
        }
        puVar7 = puVar7 + 5;
        local_24 = local_24 + 1;
        local_40 = puVar8;
      } while (local_24 < DAT_0064810c);
    }
    uVar2 = 0;
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}

