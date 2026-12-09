/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00412760 FUN_00412760
 * Signature and identifiers may be inferred. Body: 00412760-00413004
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00412760(int param_1,undefined4 param_2)

{
  float fVar1;
  float fVar2;
  int iVar3;
  uint *puVar4;
  float *pfVar5;
  float *pfVar6;
  uint uVar7;
  int iVar8;
  float *pfVar9;
  uint *puVar10;
  uint uVar11;
  int iVar12;
  int *piVar13;
  uint *puVar14;
  float *pfVar15;
  float *pfVar16;
  float *pfVar17;
  float local_4278 [4096];
  undefined1 local_278 [64];
  undefined1 local_238 [64];
  undefined1 local_1f8 [64];
  undefined1 local_1b8 [64];
  float local_178 [17];
  float local_134;
  float local_130;
  float local_124;
  float local_120;
  undefined1 local_11c [16];
  undefined1 local_10c [16];
  undefined1 local_fc [16];
  undefined1 local_ec [16];
  undefined1 local_dc [16];
  uint local_cc;
  undefined4 uStack_c8;
  float local_c0;
  float local_bc;
  uint local_b4;
  undefined4 uStack_b0;
  undefined1 local_ac [16];
  undefined1 local_9c [20];
  float local_88;
  float local_84;
  int local_80;
  int local_7c;
  uint local_78;
  int iStack_74;
  int local_70;
  float local_6c;
  int local_68;
  float local_64;
  int local_60;
  float local_5c;
  float local_58;
  float local_54;
  int local_50;
  float local_4c;
  float local_48;
  int local_44;
  float local_40;
  float *local_3c;
  float local_38;
  float local_34;
  float *local_30;
  float *local_2c;
  float *local_28;
  int local_24;
  float *local_20;
  undefined4 *local_1c;
  float *local_18;
  float *local_14;
  float *local_10;
  int local_c;
  float *local_8;
  
  local_8 = (float *)0x41276d;
  local_44 = *(int *)(param_1 + 0x94);
  local_1c = *(undefined4 **)(param_1 + 0x98);
  local_14 = *(float **)(param_1 + 0x90);
  iVar12 = *(int *)(param_1 + 0x8c) * 0x28;
  iStack_74 = 0;
  local_78 = *(uint *)(iVar12 + 0x24 + *(int *)(param_1 + 0x38));
  local_38 = *(float *)(param_1 + 0x9c);
  local_4c = (float)local_78 + (float)local_14;
  DAT_00647e38 = (uint)ROUND(local_4c - _DAT_004ce1f4);
  iVar3 = DAT_00647e38;
  thunk_FUN_0042dc50(local_1f8,param_2);
  thunk_FUN_0042cbd0(local_238,&DAT_004cde7c,local_1f8);
  if (*(int *)(param_1 + 0x18) != 0) {
    iVar3 = thunk_FUN_004a5a20(*(int *)(param_1 + 0x88) + iVar3 * 0x28,local_1f8);
    if (iVar3 == 0) {
      return 0;
    }
    thunk_FUN_0042cbd0(local_278,local_238,&DAT_0057d728);
    DAT_00632c80 = DAT_00632c80 + 1;
  }
  DAT_00647e38 = (uint)ROUND((float)local_14 - _DAT_004ce1f4);
  piVar13 = (int *)(iVar12 + *(int *)(param_1 + 0x38));
  iVar3 = piVar13[9];
  local_48 = (float)local_14 - (float)(int)DAT_00647e38;
  if (DAT_00647e38 == *piVar13 + -1) {
    local_30 = (float *)(*(int *)(param_1 + 0x48) +
                        (iVar3 + DAT_00647e38) * *(int *)(param_1 + 0x3c) * 0xc);
    local_28 = (float *)(*(int *)(param_1 + 0x48) + *(int *)(param_1 + 0x3c) * iVar3 * 0xc);
  }
  else {
    local_30 = (float *)(*(int *)(param_1 + 0x48) +
                        (iVar3 + DAT_00647e38) * *(int *)(param_1 + 0x3c) * 0xc);
    local_28 = local_30 + *(int *)(param_1 + 0x3c) * 3;
  }
  DAT_00647e38 = (uint)ROUND((float)local_1c - _DAT_004ce1f4);
  local_40 = (float)local_1c - (float)(int)DAT_00647e38;
  piVar13 = (int *)(*(int *)(param_1 + 0x38) + local_44 * 0x28);
  iVar3 = piVar13[9];
  iVar12 = *(int *)(param_1 + 0x3c);
  if (DAT_00647e38 == *piVar13 - 1U) {
    local_3c = (float *)(*(int *)(param_1 + 0x48) + (DAT_00647e38 + iVar3) * iVar12 * 0xc);
    local_2c = (float *)(*(int *)(param_1 + 0x48) + iVar12 * iVar3 * 0xc);
  }
  else {
    local_3c = (float *)(*(int *)(param_1 + 0x48) + (DAT_00647e38 + iVar3) * iVar12 * 0xc);
    local_2c = local_3c + iVar12 * 3;
  }
  local_68 = *(int *)(param_1 + 0x18);
  local_70 = *(int *)(param_1 + 0x14);
  local_1c = *(undefined4 **)(param_1 + 0x40);
  local_44 = *(int *)(param_1 + 0x20);
  local_4c = *(float *)(param_1 + 0x24);
  local_24 = 0;
  if (0 < iVar12) {
    pfVar15 = (float *)(local_1c + 0x13);
    do {
      pfVar17 = local_3c;
      local_14 = pfVar15;
      thunk_FUN_00410820(local_ac,local_30);
      thunk_FUN_00410820(local_9c,local_28);
      thunk_FUN_00410820(local_11c,pfVar17);
      thunk_FUN_00410820(local_fc,local_2c);
      thunk_FUN_00498400(local_dc,local_ac,local_9c,local_48);
      thunk_FUN_00498400(local_ec,local_11c,local_fc,local_40);
      thunk_FUN_00498400(local_10c,local_dc,local_ec,local_38);
      local_20 = (float *)*local_1c;
      if (0 < (int)local_20) {
        thunk_FUN_004980a0(local_178,local_10c);
        pfVar9 = local_30;
        if (((uint)local_30[1] & 0x2000) != 0) {
          pfVar5 = local_178;
          local_c = 3;
          local_10 = pfVar5;
          do {
            iVar3 = 3;
            local_10 = pfVar5;
            do {
              *pfVar5 = -*pfVar5;
              pfVar5 = pfVar5 + 1;
              iVar3 = iVar3 + -1;
            } while (iVar3 != 0);
            pfVar5 = local_10 + 4;
            local_c = local_c + -1;
            local_10 = pfVar5;
          } while (local_c != 0);
        }
        fVar1 = (*local_28 - *pfVar9) * local_48 + *pfVar9;
        local_88 = (local_28[1] - pfVar9[1]) * local_48 + pfVar9[1];
        local_84 = (local_28[2] - pfVar9[2]) * local_48 + pfVar9[2];
        local_124 = (local_2c[1] - pfVar17[1]) * local_40 + pfVar17[1];
        local_120 = (local_2c[2] - pfVar17[2]) * local_40 + pfVar17[2];
        local_5c = (((*local_2c - *pfVar17) * local_40 + *pfVar17) - fVar1) * local_38 + fVar1 +
                   pfVar15[-2];
        local_58 = (local_124 - local_88) * local_38 + local_88 + pfVar15[-1];
        local_54 = (local_120 - local_84) * local_38 + local_84 + *pfVar15;
        thunk_FUN_0042cef0(local_178,&local_5c);
        pfVar17 = local_20;
        iVar12 = local_68;
        local_6c = pfVar15[-6];
        local_64 = pfVar15[-4];
        fVar1 = pfVar15[-3];
        DAT_00647e38 = (uint)ROUND(local_6c - _DAT_004ce1f4);
        uStack_c8 = 0;
        local_cc = DAT_00647e38;
        local_34 = local_6c - (float)DAT_00647e38;
        iVar3 = *(int *)(*(int *)(param_1 + 0x38) + 0x24 + (int)pfVar15[-7] * 0x28);
        if (DAT_00647e38 == *(int *)(*(int *)(param_1 + 0x38) + (int)pfVar15[-7] * 0x28) - 1U) {
          puVar10 = (uint *)(*(int *)(param_1 + 0x48) +
                            ((DAT_00647e38 + iVar3) * *(int *)(param_1 + 0x3c) + local_24) * 0xc);
          local_10 = (float *)(*(int *)(param_1 + 0x48) +
                              (*(int *)(param_1 + 0x3c) * iVar3 + local_24) * 0xc);
        }
        else {
          puVar10 = (uint *)(*(int *)(param_1 + 0x48) +
                            ((DAT_00647e38 + iVar3) * *(int *)(param_1 + 0x3c) + local_24) * 0xc);
          local_10 = (float *)(puVar10 + *(int *)(param_1 + 0x3c) * 3);
        }
        DAT_00647e38 = (uint)ROUND(local_64 - _DAT_004ce1f4);
        local_b4 = DAT_00647e38;
        uStack_b0 = 0;
        piVar13 = (int *)(*(int *)(param_1 + 0x38) + (int)pfVar15[-5] * 0x28);
        local_c = piVar13[9];
        local_18 = (float *)(local_64 - (float)DAT_00647e38);
        iVar3 = *(int *)(param_1 + 0x3c);
        if (DAT_00647e38 == *piVar13 - 1U) {
          puVar14 = (uint *)(*(int *)(param_1 + 0x48) +
                            ((local_c + DAT_00647e38) * iVar3 + local_24) * 0xc);
          puVar4 = (uint *)(*(int *)(param_1 + 0x48) + (iVar3 * local_c + local_24) * 0xc);
        }
        else {
          puVar14 = (uint *)(*(int *)(param_1 + 0x48) +
                            ((local_c + DAT_00647e38) * iVar3 + local_24) * 0xc);
          puVar4 = puVar14 + iVar3 * 3;
        }
        uVar7 = ((puVar10[2] >> 10 & 7) << 3 | puVar10[1] >> 10 & 7) << 3 | *puVar10 >> 10 & 7;
        uVar11 = ((puVar14[2] >> 10 & 7) << 3 | puVar14[1] >> 10 & 7) << 3 | *puVar14 >> 10 & 7;
        if ((local_34 == 0.0) && ((float)local_18 == 0.0)) {
          iVar3 = uVar7 * (int)local_20 * 0x10 + (int)local_14[-8];
          local_8 = (float *)(uVar11 * (int)local_20 * 0x10 + (int)local_14[-8]);
          if (0 < (int)local_20) {
            local_60 = (int)local_8 - iVar3;
            local_18 = local_20;
            iVar8 = -iVar3;
            local_c = (int)local_4278 + iVar8;
            local_10 = (float *)((int)local_4278 + iVar8 + 4);
            pfVar15 = (float *)(iVar3 + 4);
            pfVar9 = local_8;
            do {
              pfVar5 = pfVar15 + 4;
              *(float *)((int)local_4278 + (-0x10 - (int)local_8) + (int)(pfVar9 + 4)) =
                   (*pfVar9 - pfVar15[-1]) * fVar1 + pfVar15[-1];
              *(float *)((int)local_4278 + iVar8 + -0x10 + (int)pfVar5) =
                   (*(float *)(local_60 + -0x10 + (int)pfVar5) - *pfVar15) * fVar1 + *pfVar15;
              *(float *)((int)local_4278 + iVar8 + -0xc + (int)pfVar5) =
                   (pfVar9[2] - pfVar15[1]) * fVar1 + pfVar15[1];
              local_18 = (float *)((int)local_18 + -1);
              pfVar15 = pfVar5;
              pfVar9 = pfVar9 + 4;
            } while (local_18 != (float *)0x0);
            local_18 = (float *)0x0;
          }
        }
        else {
          fVar2 = local_14[-8];
          iVar3 = uVar7 * (int)local_20 * 0x10 + (int)fVar2;
          local_50 = ((((uint)local_10[2] >> 10 & 7) << 3 | (uint)local_10[1] >> 10 & 7) << 3 |
                     (uint)*local_10 >> 10 & 7) * (int)local_20 * 0x10 + (int)fVar2;
          local_8 = (float *)(uVar11 * (int)local_20 * 0x10 + (int)fVar2);
          pfVar15 = (float *)((((puVar4[2] >> 10 & 7) << 3 | puVar4[1] >> 10 & 7) << 3 |
                              *puVar4 >> 10 & 7) * (int)local_20 * 0x10 + (int)fVar2);
          if (0 < (int)local_20) {
            pfVar9 = local_8 + 2;
            local_7c = local_50 - iVar3;
            iStack_74 = (int)pfVar15 - iVar3;
            local_60 = (int)local_8 - iVar3;
            local_c = (int)local_4278 + -iVar3;
            local_10 = (float *)((int)local_4278 + -iVar3 + 4);
            local_80 = (int)pfVar15 - (int)local_8;
            iVar8 = local_50 - (int)pfVar15;
            local_50 = (int)local_4278 + -(int)pfVar15;
            local_8 = local_20;
            pfVar5 = (float *)(iVar3 + 4);
            pfVar16 = pfVar15;
            do {
              pfVar6 = pfVar5 + 4;
              fVar2 = (*(float *)(iVar8 + (int)pfVar16) - pfVar5[-1]) * local_34 + pfVar5[-1];
              local_c0 = (*(float *)(local_7c + -0x10 + (int)pfVar6) - *pfVar5) * local_34 + *pfVar5
              ;
              local_bc = (*(float *)(local_80 + (int)pfVar9 + iVar8) - pfVar5[1]) * local_34 +
                         pfVar5[1];
              local_134 = (*(float *)(iStack_74 + -0x10 + (int)pfVar6) -
                          *(float *)((int)pfVar5 + local_60)) * (float)local_18 +
                          *(float *)((int)pfVar5 + local_60);
              local_130 = (*(float *)(local_80 + (int)pfVar9) - *pfVar9) * (float)local_18 + *pfVar9
              ;
              *(float *)((int)local_4278 + -(int)pfVar15 + -0x10 + (int)(pfVar16 + 4)) =
                   (((*pfVar16 - pfVar9[-2]) * (float)local_18 + pfVar9[-2]) - fVar2) * fVar1 +
                   fVar2;
              *(float *)((int)pfVar5 + local_c) = (local_134 - local_c0) * fVar1 + local_c0;
              *(float *)((int)pfVar5 + (int)local_10) = (local_130 - local_bc) * fVar1 + local_bc;
              local_8 = (float *)((int)local_8 + -1);
              pfVar5 = pfVar6;
              pfVar9 = pfVar9 + 4;
              pfVar16 = pfVar16 + 4;
            } while (local_8 != (float *)0x0);
          }
        }
        if (local_68 != 0) {
          thunk_FUN_0042cbd0(local_1b8,local_178,local_278);
          thunk_FUN_00494f00(iVar12,local_4278,local_1b8,pfVar17);
          local_68 = iVar12 + (int)pfVar17 * 0x20;
        }
        iVar3 = local_70;
        if (local_70 != 0) {
          thunk_FUN_0042cbd0(local_1b8,local_178,local_238);
          thunk_FUN_00494e60(iVar3,local_4278,local_1b8,pfVar17);
          local_70 = iVar3 + (int)pfVar17 * 0x10;
        }
        local_44 = local_44 + (int)pfVar17 * 0x10;
        local_4c = (float)((int)local_4c + (int)pfVar17 * 0x10);
        pfVar15 = local_14;
        pfVar17 = local_3c;
      }
      pfVar15 = pfVar15 + 0x18;
      local_30 = local_30 + 3;
      local_28 = local_28 + 3;
      local_3c = pfVar17 + 3;
      local_2c = local_2c + 3;
      local_1c = local_1c + 0x18;
      local_24 = local_24 + 1;
    } while (local_24 < *(int *)(param_1 + 0x3c));
  }
  return 1;
}

