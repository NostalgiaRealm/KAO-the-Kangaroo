// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00411d70

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00411d70(int param_1,undefined4 param_2)

{
  int *piVar1;
  ushort uVar2;
  float fVar3;
  undefined1 *puVar4;
  float fVar5;
  float fVar6;
  undefined1 *puVar7;
  int iVar8;
  float *pfVar9;
  ushort *puVar10;
  float *pfVar11;
  int iVar12;
  uint uVar13;
  undefined1 *puVar14;
  float *pfVar15;
  int iVar16;
  float *pfVar17;
  float local_4250 [4096];
  float local_250 [16];
  float local_210 [16];
  float local_1d0 [16];
  float local_190 [16];
  float local_150 [17];
  float local_10c;
  float local_108;
  float local_104 [4];
  uint local_f4;
  undefined4 uStack_f0;
  float local_ec [4];
  undefined1 local_dc [16];
  float local_cc [4];
  undefined1 local_bc [16];
  uint local_ac;
  undefined4 uStack_a8;
  int local_a4 [4];
  undefined1 local_94 [20];
  float local_80;
  float local_7c;
  ushort *local_78;
  undefined1 *local_74;
  int local_70;
  float local_6c;
  float local_68;
  undefined1 *local_64;
  uint local_60;
  float *pfStack_5c;
  float local_58;
  float local_54;
  int *local_50;
  float *local_4c;
  float *local_48;
  float *local_44;
  undefined1 *local_40;
  undefined1 *local_3c;
  float *local_38;
  undefined1 *local_34;
  float *local_30;
  undefined1 *local_2c;
  float *local_28;
  float *local_24;
  float *local_20;
  float *local_1c;
  float *local_18;
  float *local_14;
  ushort *puVar18;
  float *pfVar19;
  
  FUN_004b3b20();
  local_3c = *(undefined1 **)(param_1 + 0x94);
  fVar3 = *(float *)(param_1 + 0x90);
  iVar16 = *(int *)(param_1 + 0x8c) * 0x28;
  local_34 = *(undefined1 **)(param_1 + 0x9c);
  local_60 = *(uint *)(iVar16 + 0x24 + *(int *)(param_1 + 0x38));
  pfStack_5c = (float *)((float)local_60 + fVar3);
  DAT_00647e38 = (uint)ROUND((float)pfStack_5c - _DAT_004ce1f4);
  iVar8 = DAT_00647e38;
  local_18 = local_210;
  local_14 = (float *)param_2;
  local_1c = (float *)0x411df2;
  thunk_FUN_0042dc50();
  local_1c = local_210;
  local_24 = local_1d0;
  local_20 = (float *)&DAT_004cde7c;
  local_28 = (float *)0x411e0a;
  thunk_FUN_0042cbd0();
  if (*(int *)(param_1 + 0x18) != 0) {
    local_14 = local_210;
    local_18 = (float *)(*(int *)(param_1 + 0x88) + iVar8 * 0x28);
    local_1c = (float *)0x411e2d;
    iVar8 = thunk_FUN_004a5a20();
    if (iVar8 == 0) {
      return 0;
    }
    local_18 = local_1d0;
    local_14 = (float *)&DAT_0057d728;
    local_1c = local_250;
    local_20 = (float *)0x411e53;
    thunk_FUN_0042cbd0();
  }
  DAT_00647e38 = (uint)ROUND(fVar3 - _DAT_004ce1f4);
  iVar8 = *(int *)(iVar16 + 0x24 + *(int *)(param_1 + 0x38));
  local_40 = (undefined1 *)(fVar3 - (float)(int)DAT_00647e38);
  if (DAT_00647e38 == *(int *)(iVar16 + *(int *)(param_1 + 0x38)) + -1) {
    iVar16 = *(int *)(param_1 + 0x44) + (iVar8 + DAT_00647e38) * *(int *)(param_1 + 0x3c) * 0x14;
    local_20 = (float *)(*(int *)(param_1 + 0x44) + *(int *)(param_1 + 0x3c) * iVar8 * 0x14);
  }
  else {
    iVar16 = *(int *)(param_1 + 0x44) + (iVar8 + DAT_00647e38) * *(int *)(param_1 + 0x3c) * 0x14;
    local_20 = (float *)(iVar16 + *(int *)(param_1 + 0x3c) * 0x14);
  }
  DAT_00647e38 = (uint)ROUND((float)local_18 - _DAT_004ce1f4);
  piVar1 = (int *)(*(int *)(param_1 + 0x38) + (int)local_3c * 0x28);
  iVar8 = piVar1[9];
  local_38 = (float *)((float)local_18 - (float)(int)DAT_00647e38);
  iVar12 = *(int *)(param_1 + 0x3c);
  if (DAT_00647e38 == *piVar1 - 1U) {
    local_28 = (float *)(*(int *)(param_1 + 0x44) + (DAT_00647e38 + iVar8) * iVar12 * 0x14);
    local_48 = (float *)(*(int *)(param_1 + 0x44) + iVar12 * iVar8 * 0x14);
  }
  else {
    local_28 = (float *)(*(int *)(param_1 + 0x44) + (DAT_00647e38 + iVar8) * iVar12 * 0x14);
    local_48 = local_28 + iVar12 * 5;
  }
  local_74 = *(undefined1 **)(param_1 + 0x18);
  local_64 = *(undefined1 **)(param_1 + 0x14);
  local_70 = *(int *)(param_1 + 0x20);
  local_3c = *(undefined1 **)(param_1 + 0x24);
  local_2c = (undefined1 *)0x0;
  if (0 < iVar12) {
    local_4c = local_28 + 4;
    pfVar17 = (float *)(*(int *)(param_1 + 0x40) + 0x4c);
    local_48 = local_48 + 4;
    pfVar11 = (float *)(iVar16 + 0x10);
    local_44 = (float *)((int)local_20 + 0x10);
    do {
      local_18 = (float *)local_bc;
      local_1c = (float *)0x411fa3;
      pfStack_5c = pfVar11;
      local_14 = (float *)iVar16;
      thunk_FUN_00410590();
      local_1c = local_20;
      local_24 = (float *)0x411fb3;
      local_20 = local_cc;
      thunk_FUN_00410590();
      local_24 = local_28;
      local_2c = (undefined1 *)0x411fc3;
      local_28 = local_ec;
      thunk_FUN_00410590();
      local_30 = local_104;
      local_2c = (undefined1 *)local_1c;
      local_34 = (undefined1 *)0x411fd3;
      thunk_FUN_00410590();
      local_38 = local_cc;
      local_34 = local_40;
      local_3c = local_bc;
      local_40 = local_dc;
      local_44 = (float *)0x411ff1;
      thunk_FUN_00498400();
      local_48 = local_104;
      local_44 = local_38;
      local_4c = local_ec;
      local_50 = local_a4;
      local_54 = 5.980808e-39;
      thunk_FUN_00498400();
      local_18 = (float *)local_a4;
      local_1c = (float *)local_dc;
      local_14 = (float *)local_34;
      local_20 = (float *)local_94;
      local_24 = (float *)0x412030;
      thunk_FUN_00498400();
      puVar4 = (undefined1 *)*local_18;
      local_14 = pfVar17;
      if (0 < (int)puVar4) {
        local_14 = (float *)local_94;
        local_18 = local_150;
        local_1c = (float *)0x412056;
        thunk_FUN_004980a0();
        if ((*(byte *)(iVar16 + 1) & 0x80) != 0) {
          pfVar15 = local_150;
          iVar8 = 3;
          do {
            iVar12 = 3;
            pfVar9 = pfVar15;
            do {
              *pfVar9 = -*pfVar9;
              pfVar9 = pfVar9 + 1;
              iVar12 = iVar12 + -1;
            } while (iVar12 != 0);
            pfVar15 = pfVar15 + 4;
            iVar8 = iVar8 + -1;
          } while (iVar8 != 0);
        }
        fVar3 = (local_44[-2] - pfVar11[-2]) * (float)local_40 + pfVar11[-2];
        local_80 = (local_44[-1] - pfVar11[-1]) * (float)local_40 + pfVar11[-1];
        local_7c = (*local_44 - *pfVar11) * (float)local_40 + *pfVar11;
        local_10c = (local_48[-1] - local_4c[-1]) * (float)local_38 + local_4c[-1];
        local_18 = local_150;
        local_108 = (*local_48 - *local_4c) * (float)local_38 + *local_4c;
        local_14 = &local_58;
        local_58 = (((local_48[-2] - local_4c[-2]) * (float)local_38 + local_4c[-2]) - fVar3) *
                   (float)local_34 + fVar3 + pfVar17[-2];
        local_54 = (local_10c - local_80) * (float)local_34 + local_80 + pfVar17[-1];
        local_50 = (int *)((local_108 - local_7c) * (float)local_34 + local_7c + *pfVar17);
        local_1c = (float *)0x41213d;
        thunk_FUN_0042cef0();
        puVar7 = local_74;
        local_68 = pfVar17[-6];
        local_6c = pfVar17[-4];
        fVar3 = pfVar17[-3];
        DAT_00647e38 = (uint)ROUND(local_68 - _DAT_004ce1f4);
        uStack_f0 = 0;
        local_f4 = DAT_00647e38;
        local_30 = (float *)(local_68 - (float)DAT_00647e38);
        iVar8 = *(int *)(*(int *)(param_1 + 0x38) + 0x24 + (int)pfVar17[-7] * 0x28);
        iVar12 = *(int *)(param_1 + 0x3c);
        if (DAT_00647e38 == *(int *)(*(int *)(param_1 + 0x38) + (int)pfVar17[-7] * 0x28) - 1U) {
          local_78 = (ushort *)
                     (*(int *)(param_1 + 0x44) +
                     (int)(local_2c + (DAT_00647e38 + iVar8) * iVar12) * 0x14);
          local_24 = (float *)(*(int *)(param_1 + 0x44) + (int)(local_2c + iVar12 * iVar8) * 0x14);
        }
        else {
          local_78 = (ushort *)
                     (*(int *)(param_1 + 0x44) +
                     (int)(local_2c + (DAT_00647e38 + iVar8) * iVar12) * 0x14);
          local_24 = (float *)(local_78 + iVar12 * 10);
        }
        DAT_00647e38 = (uint)ROUND(local_6c - _DAT_004ce1f4);
        local_ac = DAT_00647e38;
        uStack_a8 = 0;
        piVar1 = (int *)(*(int *)(param_1 + 0x38) + (int)pfVar17[-5] * 0x28);
        iVar8 = piVar1[9];
        fVar6 = local_6c - (float)DAT_00647e38;
        iVar12 = *(int *)(param_1 + 0x3c);
        if (DAT_00647e38 == *piVar1 - 1U) {
          puVar18 = (ushort *)(*(int *)(param_1 + 0x44) + (int)(local_2c + iVar12 * iVar8) * 0x14);
          puVar10 = (ushort *)
                    (*(int *)(param_1 + 0x44) +
                    (int)(local_2c + (DAT_00647e38 + iVar8) * iVar12) * 0x14);
        }
        else {
          puVar10 = (ushort *)
                    (*(int *)(param_1 + 0x44) +
                    (int)(local_2c + (DAT_00647e38 + iVar8) * iVar12) * 0x14);
          puVar18 = puVar10 + iVar12 * 10;
        }
        uVar2 = *(ushort *)local_24;
        uVar13 = *local_78 & 0x7fff;
        if (((float)local_30 == _DAT_004c7084) && (fVar6 == _DAT_004c7084)) {
          if (fVar3 == _DAT_004c7084) {
            puVar14 = puVar4 + 1;
            pfVar17 = (float *)(uVar13 * (int)puVar4 * 0x10 + (int)local_14[-8]);
            pfVar11 = local_4250;
            do {
              *pfVar11 = *pfVar17;
              pfVar11[1] = pfVar17[1];
              pfVar11[2] = pfVar17[2];
              pfVar11[3] = pfVar17[3];
              pfVar17 = pfVar17 + 4;
              puVar14 = puVar14 + -1;
              pfVar11 = pfVar11 + 4;
            } while (puVar14 != (undefined1 *)0x0);
          }
          else {
            puVar14 = puVar4 + 1;
            pfVar11 = local_4250 + 2;
            pfVar17 = (float *)(uVar13 * (int)puVar4 * 0x10 + (int)local_14[-8]);
            pfVar15 = (float *)((*puVar10 & 0x7fff) * (int)puVar4 * 0x10 + (int)local_14[-8]);
            do {
              puVar14 = puVar14 + -1;
              pfVar11[-2] = (*pfVar15 - *pfVar17) * fVar3 + *pfVar17;
              pfVar11[-1] = (pfVar15[1] - pfVar17[1]) * fVar3 + pfVar17[1];
              *pfVar11 = (pfVar15[2] - pfVar17[2]) * fVar3 + pfVar17[2];
              pfVar11 = pfVar11 + 4;
              pfVar17 = pfVar17 + 4;
              pfVar15 = pfVar15 + 4;
            } while (puVar14 != (undefined1 *)0x0);
          }
        }
        else {
          fVar5 = local_14[-8];
          local_24 = (float *)(puVar4 + 1);
          pfVar11 = local_4250 + 2;
          pfVar17 = (float *)(uVar13 * (int)puVar4 * 0x10 + (int)local_14[-8]);
          pfVar15 = (float *)((*puVar10 & 0x7fff) * (int)puVar4 * 0x10 + (int)fVar5);
          pfVar9 = (float *)((uVar2 & 0x7fff) * (int)puVar4 * 0x10 + (int)fVar5);
          pfVar19 = (float *)((*puVar18 & 0x7fff) * (int)puVar4 * 0x10 + (int)fVar5);
          do {
            fVar5 = (*pfVar9 - *pfVar17) * (float)local_30 + *pfVar17;
            pfVar11[-2] = (((*pfVar19 - *pfVar15) * fVar6 + *pfVar15) - fVar5) * fVar3 + fVar5;
            fVar5 = (pfVar9[1] - pfVar17[1]) * (float)local_30 + pfVar17[1];
            pfVar11[-1] = (((pfVar19[1] - pfVar15[1]) * fVar6 + pfVar15[1]) - fVar5) * fVar3 + fVar5
            ;
            fVar5 = (pfVar9[2] - pfVar17[2]) * (float)local_30 + pfVar17[2];
            local_24 = (float *)((int)local_24 + -1);
            *pfVar11 = (((pfVar19[2] - pfVar15[2]) * fVar6 + pfVar15[2]) - fVar5) * fVar3 + fVar5;
            pfVar11 = pfVar11 + 4;
            pfVar17 = pfVar17 + 4;
            pfVar15 = pfVar15 + 4;
            pfVar9 = pfVar9 + 4;
            pfVar19 = pfVar19 + 4;
          } while (local_24 != (float *)0x0);
        }
        if (local_74 != (undefined1 *)0x0) {
          local_14 = local_250;
          local_18 = local_150;
          local_1c = local_190;
          local_20 = (float *)0x412470;
          thunk_FUN_0042cbd0();
          local_24 = local_190;
          local_28 = local_4250;
          local_2c = puVar7;
          local_30 = (float *)0x412485;
          local_20 = (float *)puVar4;
          thunk_FUN_00494f00();
          local_74 = puVar7 + (int)puVar4 * 0x20;
        }
        puVar7 = local_64;
        if (local_64 != (undefined1 *)0x0) {
          local_14 = local_1d0;
          local_18 = local_150;
          local_1c = local_190;
          local_20 = (float *)0x4124b3;
          thunk_FUN_0042cbd0();
          local_24 = local_190;
          local_28 = local_4250;
          local_2c = puVar7;
          local_30 = (float *)0x4124c8;
          local_20 = (float *)puVar4;
          thunk_FUN_00494e60();
          local_64 = puVar7 + (int)puVar4 * 0x10;
        }
        local_70 = local_70 + (int)puVar4 * 0x10;
        local_3c = local_3c + (int)puVar4 * 0x10;
        pfVar11 = pfStack_5c;
      }
      iVar16 = iVar16 + 0x14;
      local_20 = (float *)((int)local_20 + 0x14);
      local_44 = local_44 + 5;
      local_28 = local_28 + 5;
      local_4c = local_4c + 5;
      pfVar11 = pfVar11 + 5;
      local_48 = local_48 + 5;
      pfVar17 = local_14 + 0x18;
      local_2c = local_2c + 1;
    } while ((int)local_2c < *(int *)(param_1 + 0x3c));
  }
  return 1;
}


