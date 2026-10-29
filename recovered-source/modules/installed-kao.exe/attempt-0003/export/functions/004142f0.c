/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004142f0 FUN_004142f0
 * Signature and identifiers may be inferred. Body: 004142f0-00414727
 * Decompiler message: 
 */

ushort * FUN_004142f0(int param_1,ushort *param_2,int param_3,byte param_4,uint param_5,int param_6,
                     uint param_7)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  float *pfVar4;
  byte bVar5;
  int iVar6;
  int iVar7;
  float fVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  ushort *puVar12;
  undefined4 *puVar13;
  int iVar14;
  float *pfVar15;
  undefined4 *puVar16;
  uint local_a0c;
  uint *local_a08;
  uint local_a04;
  uint local_a00;
  int local_9fc;
  uint local_9f4;
  int local_9ec;
  float local_9e0 [8];
  undefined4 local_9c0 [8];
  undefined4 local_9a0 [8];
  uint local_980 [64];
  float local_880 [32];
  float local_800 [512];
  
  iVar2 = *(int *)(param_1 + 0x18);
  if (param_3 < 1) {
    return param_2;
  }
  local_9ec = param_3;
  do {
    uVar9 = (uint)(char)*param_2;
    bVar5 = *(byte *)((int)param_2 + 1);
    param_2 = param_2 + 1;
    iVar14 = (uVar9 ^ (int)uVar9 >> 0x1f) - ((int)uVar9 >> 0x1f);
    if (param_4 != 0xff) {
      bVar5 = (byte)(((uint)bVar5 * (uint)param_4) / 0xff);
    }
    local_9f4 = (uint)bVar5;
    uVar3 = ~param_7;
    if (bVar5 != 0xff) {
      uVar3 = uVar3 >> 1;
    }
    if ((uVar3 & 1) == 0) {
      local_a0c = -1;
      local_a04 = 0;
      local_a00 = 0xffffffff;
      local_9fc = 0;
      uVar3 = -1;
      if (0 < iVar14) {
        local_a08 = local_980;
        uVar10 = *(byte *)(param_1 + 0xa9) + 0xff;
        pfVar4 = local_800 + 1;
        puVar12 = param_2;
        do {
          fVar8 = (float)((uint)*puVar12 * 0x20 + iVar2);
          uVar1 = puVar12[1];
          puVar12 = puVar12 + 2;
          pfVar4[-1] = *(float *)((int)fVar8 + 0x10);
          *pfVar4 = *(float *)((int)fVar8 + 0x14);
          pfVar4[1] = *(float *)((int)fVar8 + 8);
          pfVar4[2] = *(float *)((int)fVar8 + 0xc);
          pfVar4[6] = fVar8;
          pfVar4[3] = (float)(&DAT_00522154)[uVar10 & uVar1];
          pfVar4[4] = (float)(&DAT_00522154)[uVar1 >> 8 & uVar10];
          pfVar4[5] = (float)(*(uint *)((int)fVar8 + 0x1c) & 0xffffff | local_9f4 << 0x18);
          uVar3 = *(uint *)((int)fVar8 + 0x18);
          *local_a08 = uVar3;
          local_a00 = local_a00 & uVar3;
          local_a04 = local_a04 | uVar3;
          if (((uVar3 & 0x10) != 0) && ((int)local_a0c < 0)) {
            local_a0c = local_9fc;
          }
          local_a08 = local_a08 + 1;
          local_9fc = local_9fc + 1;
          pfVar4 = pfVar4 + 8;
          uVar3 = local_a0c;
        } while (local_9fc < iVar14);
      }
      param_2 = param_2 + iVar14 * 2;
      if (local_a00 == 0) {
        if ((local_a04 & 0x10) == 0) {
          if ((int)uVar9 < 0) {
            thunk_FUN_0043a3f0(local_800,-uVar9);
          }
          else {
            thunk_FUN_00439550(local_800,uVar9);
          }
          DAT_00632c94 = DAT_00632c94 + -2 + iVar14;
        }
        else {
          if ((int)uVar3 < 4) {
            local_9fc = iVar14 + -2;
            local_a0c = 0;
          }
          else {
            if ((int)uVar9 < 0) {
              thunk_FUN_0043a3f0(local_800);
            }
            else {
              thunk_FUN_00439550(local_800,uVar3);
            }
            local_9fc = iVar14 - uVar3;
            DAT_00632c94 = DAT_00632c94 + -2 + uVar3;
            local_a0c = uVar3 - 2;
          }
          if (0 < local_9fc) {
            iVar14 = (local_a0c + 2) * 4;
            iVar11 = (local_a0c + 2) * 0x20;
            do {
              if ((int)uVar9 < 0) {
                uVar3 = local_a0c;
                if ((local_a0c & 1) == 0) goto LAB_00414573;
                iVar7 = iVar11;
                local_a08 = (uint *)iVar14;
                local_a04 = iVar11 + -0x20;
                local_a00 = iVar14 + -4;
              }
              else {
                uVar3 = 0;
LAB_00414573:
                local_a08 = (uint *)(iVar14 + -4);
                iVar7 = iVar11 + -0x20;
                local_a04 = iVar11;
                local_a00 = iVar14;
              }
              iVar11 = iVar11 + 0x20;
              iVar14 = iVar14 + 4;
              pfVar4 = local_800 + uVar3 * 8;
              pfVar15 = local_9e0;
              for (iVar6 = 8; iVar6 != 0; iVar6 = iVar6 + -1) {
                *pfVar15 = *pfVar4;
                pfVar4 = pfVar4 + 1;
                pfVar15 = pfVar15 + 1;
              }
              puVar13 = (undefined4 *)((int)local_800 + iVar7);
              puVar16 = local_9c0;
              for (iVar6 = 8; iVar6 != 0; iVar6 = iVar6 + -1) {
                *puVar16 = *puVar13;
                puVar13 = puVar13 + 1;
                puVar16 = puVar16 + 1;
              }
              puVar13 = (undefined4 *)((int)local_800 + local_a04);
              puVar16 = local_9a0;
              for (iVar7 = 8; iVar7 != 0; iVar7 = iVar7 + -1) {
                *puVar16 = *puVar13;
                puVar13 = puVar13 + 1;
                puVar16 = puVar16 + 1;
              }
              local_a0c = local_a0c + 1;
              if ((local_980[uVar3] &
                  *(uint *)((int)local_980 + (int)local_a08) & *(uint *)((int)local_980 + local_a00)
                  ) == 0) {
                if (((*(uint *)((int)local_980 + (int)local_a08) |
                      *(uint *)((int)local_980 + local_a00) | local_980[uVar3]) & 0x10) == 0) {
                  pfVar4 = local_9e0;
                  iVar7 = 3;
                }
                else {
                  pfVar4 = local_880;
                  iVar7 = thunk_FUN_00495520(local_880,local_9e0,3,1);
                  if (iVar7 == 0) goto LAB_004146b2;
                }
                if (param_6 == 0) {
                  if ((*pfVar4 - pfVar4[8]) * (pfVar4[0x11] - pfVar4[9]) <
                      (pfVar4[9] - pfVar4[1]) * (pfVar4[8] - pfVar4[0x10]) == param_5) {
                    thunk_FUN_00439550(pfVar4,iVar7);
                    DAT_00632c94 = DAT_00632c94 + -2 + iVar7;
                  }
                }
                else {
                  thunk_FUN_00439550(pfVar4,iVar7);
                  DAT_00632c94 = DAT_00632c94 + -2 + iVar7;
                }
              }
LAB_004146b2:
              local_9fc = local_9fc + -1;
            } while (local_9fc != 0);
          }
        }
      }
    }
    else {
      param_2 = param_2 + iVar14 * 2;
    }
    local_9ec = local_9ec + -1;
    if (local_9ec == 0) {
      return param_2;
    }
  } while( true );
}

