// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00412760

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00412760(int param_1,undefined *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  undefined *puVar4;
  int iVar5;
  uint *puVar6;
  float *pfVar7;
  float *pfVar8;
  float *pfVar9;
  uint uVar10;
  float *pfVar11;
  uint *puVar12;
  uint uVar13;
  int iVar14;
  float *pfVar15;
  undefined *puVar16;
  int iVar17;
  int *piVar18;
  uint *puVar19;
  float *pfVar20;
  float local_4278 [4096];
  float local_278 [16];
  float local_238 [16];
  float local_1f8 [16];
  undefined1 local_1b8 [64];
  float local_178 [17];
  float local_134;
  float local_130;
  float local_124;
  float local_120;
  float local_11c [4];
  undefined1 local_10c [16];
  float local_fc [4];
  undefined1 local_ec [16];
  int local_dc [4];
  uint local_cc;
  undefined4 uStack_c8;
  float local_c0;
  float local_bc;
  uint local_b4;
  undefined4 uStack_b0;
  float local_ac [4];
  undefined1 local_9c [20];
  float local_88;
  float local_84;
  int local_80;
  int local_7c;
  uint local_78;
  int iStack_74;
  float *local_70;
  float local_6c;
  float *local_68;
  float local_64;
  int local_60;
  float local_5c;
  float local_58;
  float local_54;
  undefined1 *local_50;
  float *local_4c;
  float *local_48;
  int *local_44;
  int *local_40;
  float *local_3c;
  undefined1 *local_38;
  float *local_34;
  float *local_30;
  float *local_2c;
  float *local_28;
  float *local_24;
  undefined *local_20;
  float *local_1c;
  float *local_18;
  float *local_14;
  uint *puVar21;
  
  FUN_004b3b20();
  local_44 = *(int **)(param_1 + 0x94);
  iVar17 = *(int *)(param_1 + 0x8c) * 0x28;
  iStack_74 = 0;
  local_78 = *(uint *)(iVar17 + 0x24 + *(int *)(param_1 + 0x38));
  local_38 = *(undefined1 **)(param_1 + 0x9c);
  local_4c = (float *)((float)local_78 + *(float *)(param_1 + 0x90));
  DAT_00647e38 = (uint)ROUND((float)local_4c - _DAT_004ce1f4);
  iVar5 = DAT_00647e38;
  local_18 = local_1f8;
  local_14 = (float *)param_2;
  local_1c = (float *)0x4127e2;
  thunk_FUN_0042dc50();
  local_1c = local_1f8;
  local_24 = local_238;
  local_20 = &DAT_004cde7c;
  local_28 = (float *)0x4127fa;
  thunk_FUN_0042cbd0();
  if (*(int *)(param_1 + 0x18) != 0) {
    local_14 = local_1f8;
    local_18 = (float *)(*(int *)(param_1 + 0x88) + iVar5 * 0x28);
    local_1c = (float *)0x41281d;
    iVar5 = thunk_FUN_004a5a20();
    if (iVar5 == 0) {
      return 0;
    }
    local_18 = local_238;
    local_14 = (float *)&DAT_0057d728;
    local_1c = local_278;
    local_20 = (undefined *)0x412843;
    thunk_FUN_0042cbd0();
    DAT_00632c80 = DAT_00632c80 + 1;
  }
  DAT_00647e38 = (uint)ROUND((float)local_14 - _DAT_004ce1f4);
  piVar18 = (int *)(iVar17 + *(int *)(param_1 + 0x38));
  iVar5 = piVar18[9];
  local_48 = (float *)((float)local_14 - (float)(int)DAT_00647e38);
  if (DAT_00647e38 == *piVar18 + -1) {
    local_30 = (float *)(*(int *)(param_1 + 0x48) +
                        (iVar5 + DAT_00647e38) * *(int *)(param_1 + 0x3c) * 0xc);
    local_28 = (float *)(*(int *)(param_1 + 0x48) + *(int *)(param_1 + 0x3c) * iVar5 * 0xc);
  }
  else {
    local_30 = (float *)(*(int *)(param_1 + 0x48) +
                        (iVar5 + DAT_00647e38) * *(int *)(param_1 + 0x3c) * 0xc);
    local_28 = local_30 + *(int *)(param_1 + 0x3c) * 3;
  }
  DAT_00647e38 = (uint)ROUND((float)local_1c - _DAT_004ce1f4);
  local_40 = (int *)((float)local_1c - (float)(int)DAT_00647e38);
  piVar18 = (int *)(*(int *)(param_1 + 0x38) + (int)local_44 * 0x28);
  iVar5 = piVar18[9];
  iVar17 = *(int *)(param_1 + 0x3c);
  if (DAT_00647e38 == *piVar18 - 1U) {
    local_3c = (float *)(*(int *)(param_1 + 0x48) + (DAT_00647e38 + iVar5) * iVar17 * 0xc);
    local_2c = (float *)(*(int *)(param_1 + 0x48) + iVar17 * iVar5 * 0xc);
  }
  else {
    local_3c = (float *)(*(int *)(param_1 + 0x48) + (DAT_00647e38 + iVar5) * iVar17 * 0xc);
    local_2c = local_3c + iVar17 * 3;
  }
  local_68 = *(float **)(param_1 + 0x18);
  local_70 = *(float **)(param_1 + 0x14);
  local_44 = *(int **)(param_1 + 0x20);
  local_4c = *(float **)(param_1 + 0x24);
  local_24 = (float *)0x0;
  if (0 < iVar17) {
    pfVar15 = (float *)(*(int *)(param_1 + 0x40) + 0x4c);
    do {
      pfVar20 = local_3c;
      local_18 = local_ac;
      local_14 = local_30;
      local_1c = (float *)0x41297d;
      thunk_FUN_00410820();
      local_20 = local_9c;
      local_1c = local_28;
      local_24 = (float *)0x41298d;
      thunk_FUN_00410820();
      local_28 = local_11c;
      local_2c = (float *)0x41299a;
      local_24 = pfVar20;
      thunk_FUN_00410820();
      local_30 = local_fc;
      local_34 = (float *)0x4129aa;
      thunk_FUN_00410820();
      local_38 = local_9c;
      local_34 = local_48;
      local_3c = local_ac;
      local_40 = local_dc;
      local_44 = (int *)0x4129c8;
      thunk_FUN_00498400();
      local_48 = local_fc;
      local_44 = local_40;
      local_4c = local_11c;
      local_50 = local_ec;
      local_54 = 5.984338e-39;
      thunk_FUN_00498400();
      local_18 = (float *)local_ec;
      local_1c = (float *)local_dc;
      local_14 = (float *)local_38;
      local_20 = local_10c;
      local_24 = (float *)0x412a07;
      thunk_FUN_00498400();
      local_20 = (undefined *)*local_1c;
      local_14 = pfVar15;
      if (0 < (int)local_20) {
        local_14 = (float *)local_10c;
        local_18 = local_178;
        local_1c = (float *)0x412a2d;
        thunk_FUN_004980a0();
        pfVar7 = local_30;
        if (((uint)local_30[1] & 0x2000) != 0) {
          pfVar11 = local_178;
          iVar5 = 3;
          do {
            iVar17 = 3;
            pfVar9 = pfVar11;
            do {
              *pfVar9 = -*pfVar9;
              pfVar9 = pfVar9 + 1;
              iVar17 = iVar17 + -1;
            } while (iVar17 != 0);
            pfVar11 = pfVar11 + 4;
            iVar5 = iVar5 + -1;
          } while (iVar5 != 0);
        }
        fVar1 = (*local_28 - *pfVar7) * (float)local_48 + *pfVar7;
        local_88 = (local_28[1] - pfVar7[1]) * (float)local_48 + pfVar7[1];
        local_18 = local_178;
        local_84 = (local_28[2] - pfVar7[2]) * (float)local_48 + pfVar7[2];
        local_124 = (local_2c[1] - pfVar20[1]) * (float)local_40 + pfVar20[1];
        local_14 = &local_5c;
        local_120 = (local_2c[2] - pfVar20[2]) * (float)local_40 + pfVar20[2];
        local_5c = (((*local_2c - *pfVar20) * (float)local_40 + *pfVar20) - fVar1) * (float)local_38
                   + fVar1 + pfVar15[-2];
        local_58 = (local_124 - local_88) * (float)local_38 + local_88 + pfVar15[-1];
        local_54 = (local_120 - local_84) * (float)local_38 + local_84 + *pfVar15;
        local_1c = (float *)0x412b23;
        thunk_FUN_0042cef0();
        puVar4 = local_20;
        pfVar20 = local_68;
        local_6c = pfVar15[-6];
        local_64 = pfVar15[-4];
        fVar1 = pfVar15[-3];
        DAT_00647e38 = (uint)ROUND(local_6c - _DAT_004ce1f4);
        uStack_c8 = 0;
        local_cc = DAT_00647e38;
        local_34 = (float *)(local_6c - (float)DAT_00647e38);
        iVar5 = *(int *)(*(int *)(param_1 + 0x38) + 0x24 + (int)pfVar15[-7] * 0x28);
        if (DAT_00647e38 == *(int *)(*(int *)(param_1 + 0x38) + (int)pfVar15[-7] * 0x28) - 1U) {
          puVar12 = (uint *)(*(int *)(param_1 + 0x48) +
                            (int)((int)local_24 + (DAT_00647e38 + iVar5) * *(int *)(param_1 + 0x3c))
                            * 0xc);
          puVar21 = (uint *)(*(int *)(param_1 + 0x48) +
                            (int)((int)local_24 + *(int *)(param_1 + 0x3c) * iVar5) * 0xc);
        }
        else {
          puVar12 = (uint *)(*(int *)(param_1 + 0x48) +
                            (int)((int)local_24 + (DAT_00647e38 + iVar5) * *(int *)(param_1 + 0x3c))
                            * 0xc);
          puVar21 = puVar12 + *(int *)(param_1 + 0x3c) * 3;
        }
        DAT_00647e38 = (uint)ROUND(local_64 - _DAT_004ce1f4);
        local_b4 = DAT_00647e38;
        uStack_b0 = 0;
        piVar18 = (int *)(*(int *)(param_1 + 0x38) + (int)pfVar15[-5] * 0x28);
        iVar5 = piVar18[9];
        fVar3 = local_64 - (float)DAT_00647e38;
        iVar17 = *(int *)(param_1 + 0x3c);
        if (DAT_00647e38 == *piVar18 - 1U) {
          puVar19 = (uint *)(*(int *)(param_1 + 0x48) +
                            (int)((int)local_24 + (iVar5 + DAT_00647e38) * iVar17) * 0xc);
          puVar6 = (uint *)(*(int *)(param_1 + 0x48) + (int)((int)local_24 + iVar17 * iVar5) * 0xc);
        }
        else {
          puVar19 = (uint *)(*(int *)(param_1 + 0x48) +
                            (int)((int)local_24 + (iVar5 + DAT_00647e38) * iVar17) * 0xc);
          puVar6 = puVar19 + iVar17 * 3;
        }
        uVar10 = ((puVar12[2] >> 10 & 7) << 3 | puVar12[1] >> 10 & 7) << 3 | *puVar12 >> 10 & 7;
        uVar13 = ((puVar19[2] >> 10 & 7) << 3 | puVar19[1] >> 10 & 7) << 3 | *puVar19 >> 10 & 7;
        if (((float)local_34 == _DAT_004c7084) && (fVar3 == _DAT_004c7084)) {
          iVar5 = uVar10 * (int)local_20 * 0x10 + (int)local_14[-8];
          pfVar15 = (float *)(uVar13 * (int)local_20 * 0x10 + (int)local_14[-8]);
          if (0 < (int)local_20) {
            local_60 = (int)pfVar15 - iVar5;
            local_18 = (float *)local_20;
            pfVar7 = (float *)(iVar5 + 4);
            pfVar11 = pfVar15;
            do {
              pfVar9 = pfVar7 + 4;
              *(float *)((int)local_4278 + (-0x10 - (int)pfVar15) + (int)(pfVar11 + 4)) =
                   (*pfVar11 - pfVar7[-1]) * fVar1 + pfVar7[-1];
              *(float *)((int)local_4278 + -iVar5 + -0x10 + (int)pfVar9) =
                   (*(float *)(local_60 + -0x10 + (int)pfVar9) - *pfVar7) * fVar1 + *pfVar7;
              *(float *)((int)local_4278 + -iVar5 + -0xc + (int)pfVar9) =
                   (pfVar11[2] - pfVar7[1]) * fVar1 + pfVar7[1];
              local_18 = (float *)((int)local_18 + -1);
              pfVar7 = pfVar9;
              pfVar11 = pfVar11 + 4;
            } while (local_18 != (float *)0x0);
          }
        }
        else {
          fVar2 = local_14[-8];
          iVar5 = uVar10 * (int)local_20 * 0x10 + (int)fVar2;
          local_50 = (undefined1 *)
                     ((((puVar21[2] >> 10 & 7) << 3 | puVar21[1] >> 10 & 7) << 3 |
                      *puVar21 >> 10 & 7) * (int)local_20 * 0x10 + (int)fVar2);
          iVar17 = uVar13 * (int)local_20 * 0x10 + (int)fVar2;
          pfVar15 = (float *)((((puVar6[2] >> 10 & 7) << 3 | puVar6[1] >> 10 & 7) << 3 |
                              *puVar6 >> 10 & 7) * (int)local_20 * 0x10 + (int)fVar2);
          if (0 < (int)local_20) {
            local_7c = (int)local_50 - iVar5;
            iStack_74 = (int)pfVar15 - iVar5;
            local_60 = iVar17 - iVar5;
            local_80 = (int)pfVar15 - iVar17;
            iVar14 = (int)local_50 - (int)pfVar15;
            local_50 = (undefined1 *)((int)local_4278 + -(int)pfVar15);
            pfVar7 = (float *)(iVar5 + 4);
            pfVar11 = (float *)(iVar17 + 8);
            pfVar9 = pfVar15;
            puVar16 = local_20;
            do {
              pfVar8 = pfVar7 + 4;
              fVar2 = (*(float *)(iVar14 + (int)pfVar9) - pfVar7[-1]) * (float)local_34 + pfVar7[-1]
              ;
              local_c0 = (*(float *)(local_7c + -0x10 + (int)pfVar8) - *pfVar7) * (float)local_34 +
                         *pfVar7;
              local_bc = (*(float *)(local_80 + (int)pfVar11 + iVar14) - pfVar7[1]) *
                         (float)local_34 + pfVar7[1];
              local_134 = (*(float *)(iStack_74 + -0x10 + (int)pfVar8) -
                          *(float *)((int)pfVar7 + local_60)) * fVar3 +
                          *(float *)((int)pfVar7 + local_60);
              local_130 = (*(float *)(local_80 + (int)pfVar11) - *pfVar11) * fVar3 + *pfVar11;
              *(float *)((int)local_4278 + -(int)pfVar15 + -0x10 + (int)(pfVar9 + 4)) =
                   (((*pfVar9 - pfVar11[-2]) * fVar3 + pfVar11[-2]) - fVar2) * fVar1 + fVar2;
              *(float *)((int)pfVar7 + (int)local_4278 + -iVar5) =
                   (local_134 - local_c0) * fVar1 + local_c0;
              *(float *)((int)pfVar7 + (int)local_4278 + -iVar5 + 4) =
                   (local_130 - local_bc) * fVar1 + local_bc;
              puVar16 = puVar16 + -1;
              pfVar7 = pfVar8;
              pfVar11 = pfVar11 + 4;
              pfVar9 = pfVar9 + 4;
            } while (puVar16 != (undefined *)0x0);
          }
        }
        if (local_68 != (float *)0x0) {
          local_14 = local_278;
          local_18 = local_178;
          local_1c = (float *)local_1b8;
          local_20 = (undefined *)0x412f38;
          thunk_FUN_0042cbd0();
          local_24 = (float *)local_1b8;
          local_28 = local_4278;
          local_2c = pfVar20;
          local_30 = (float *)0x412f4d;
          local_20 = puVar4;
          thunk_FUN_00494f00();
          local_68 = pfVar20 + (int)puVar4 * 8;
        }
        pfVar15 = local_70;
        if (local_70 != (float *)0x0) {
          local_14 = local_238;
          local_18 = local_178;
          local_1c = (float *)local_1b8;
          local_20 = (undefined *)0x412f7b;
          thunk_FUN_0042cbd0();
          local_24 = (float *)local_1b8;
          local_28 = local_4278;
          local_2c = pfVar15;
          local_30 = (float *)0x412f90;
          local_20 = puVar4;
          thunk_FUN_00494e60();
          local_70 = pfVar15 + (int)puVar4 * 4;
        }
        local_44 = local_44 + (int)puVar4 * 4;
        local_4c = local_4c + (int)puVar4 * 4;
        pfVar20 = local_3c;
      }
      pfVar15 = local_14 + 0x18;
      local_30 = local_30 + 3;
      local_28 = local_28 + 3;
      local_3c = pfVar20 + 3;
      local_2c = local_2c + 3;
      local_24 = (float *)((int)local_24 + 1);
    } while ((int)local_24 < *(int *)(param_1 + 0x3c));
  }
  return 1;
}


