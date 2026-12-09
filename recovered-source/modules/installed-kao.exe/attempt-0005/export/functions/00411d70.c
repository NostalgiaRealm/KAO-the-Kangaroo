/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00411d70 FUN_00411d70
 * Signature and identifiers may be inferred. Body: 00411d70-0041255c
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00411d70(int param_1,undefined4 param_2)

{
  int *piVar1;
  ushort uVar2;
  float fVar3;
  int iVar4;
  float fVar5;
  int iVar6;
  int iVar7;
  float *pfVar8;
  ushort *puVar9;
  float *pfVar10;
  uint uVar11;
  float *pfVar12;
  float *pfVar13;
  float *pfVar14;
  int iVar15;
  float local_4250 [4096];
  undefined1 local_250 [64];
  undefined1 local_210 [64];
  undefined1 local_1d0 [64];
  undefined1 local_190 [64];
  float local_150 [17];
  float local_10c;
  float local_108;
  undefined1 local_104 [16];
  uint local_f4;
  undefined4 uStack_f0;
  undefined1 local_ec [16];
  undefined1 local_dc [16];
  undefined1 local_cc [16];
  undefined1 local_bc [16];
  uint local_ac;
  undefined4 uStack_a8;
  undefined1 local_a4 [16];
  undefined1 local_94 [20];
  float local_80;
  float local_7c;
  ushort *local_78;
  int local_74;
  int local_70;
  float local_6c;
  float local_68;
  int local_64;
  uint local_60;
  float *pfStack_5c;
  float local_58;
  float local_54;
  float local_50;
  float *local_4c;
  float *local_48;
  float *local_44;
  float local_40;
  int local_3c;
  float local_38;
  float local_34;
  float local_30;
  int local_2c;
  int local_28;
  ushort *local_24;
  int local_20;
  int local_1c;
  int *local_18;
  float *local_14;
  int local_10;
  float local_c;
  float *local_8;
  
  local_8 = (float *)0x411d7d;
  local_3c = *(int *)(param_1 + 0x94);
  local_18 = *(int **)(param_1 + 0x98);
  fVar3 = *(float *)(param_1 + 0x90);
  iVar15 = *(int *)(param_1 + 0x8c) * 0x28;
  local_34 = *(float *)(param_1 + 0x9c);
  local_60 = *(uint *)(iVar15 + 0x24 + *(int *)(param_1 + 0x38));
  pfStack_5c = (float *)((float)local_60 + fVar3);
  DAT_00647e38 = (uint)ROUND((float)pfStack_5c - _DAT_004ce1f4);
  iVar7 = DAT_00647e38;
  thunk_FUN_0042dc50(local_210,param_2);
  thunk_FUN_0042cbd0(local_1d0,&DAT_004cde7c,local_210);
  if (*(int *)(param_1 + 0x18) != 0) {
    iVar7 = thunk_FUN_004a5a20(*(int *)(param_1 + 0x88) + iVar7 * 0x28,local_210);
    if (iVar7 == 0) {
      return 0;
    }
    thunk_FUN_0042cbd0(local_250,local_1d0,&DAT_0057d728);
  }
  DAT_00647e38 = (uint)ROUND(fVar3 - _DAT_004ce1f4);
  iVar7 = *(int *)(iVar15 + 0x24 + *(int *)(param_1 + 0x38));
  local_40 = fVar3 - (float)(int)DAT_00647e38;
  if (DAT_00647e38 == *(int *)(iVar15 + *(int *)(param_1 + 0x38)) + -1) {
    local_10 = *(int *)(param_1 + 0x44) + (iVar7 + DAT_00647e38) * *(int *)(param_1 + 0x3c) * 0x14;
    local_20 = *(int *)(param_1 + 0x44) + *(int *)(param_1 + 0x3c) * iVar7 * 0x14;
  }
  else {
    local_10 = *(int *)(param_1 + 0x44) + (iVar7 + DAT_00647e38) * *(int *)(param_1 + 0x3c) * 0x14;
    local_20 = local_10 + *(int *)(param_1 + 0x3c) * 0x14;
  }
  DAT_00647e38 = (uint)ROUND((float)local_18 - _DAT_004ce1f4);
  piVar1 = (int *)(*(int *)(param_1 + 0x38) + local_3c * 0x28);
  iVar7 = piVar1[9];
  local_38 = (float)local_18 - (float)(int)DAT_00647e38;
  iVar15 = *(int *)(param_1 + 0x3c);
  if (DAT_00647e38 == *piVar1 - 1U) {
    local_28 = *(int *)(param_1 + 0x44) + (DAT_00647e38 + iVar7) * iVar15 * 0x14;
    local_1c = *(int *)(param_1 + 0x44) + iVar15 * iVar7 * 0x14;
  }
  else {
    local_28 = *(int *)(param_1 + 0x44) + (DAT_00647e38 + iVar7) * iVar15 * 0x14;
    local_1c = local_28 + iVar15 * 0x14;
  }
  local_74 = *(int *)(param_1 + 0x18);
  local_18 = *(int **)(param_1 + 0x40);
  local_64 = *(int *)(param_1 + 0x14);
  local_70 = *(int *)(param_1 + 0x20);
  local_3c = *(int *)(param_1 + 0x24);
  local_2c = 0;
  if (0 < iVar15) {
    local_4c = (float *)(local_28 + 0x10);
    pfVar12 = (float *)(local_18 + 0x13);
    local_48 = (float *)(local_1c + 0x10);
    pfVar10 = (float *)(local_10 + 0x10);
    local_44 = (float *)(local_20 + 0x10);
    do {
      pfStack_5c = pfVar10;
      local_14 = pfVar12;
      thunk_FUN_00410590(local_bc,local_10);
      thunk_FUN_00410590(local_cc,local_20);
      thunk_FUN_00410590(local_ec,local_28);
      thunk_FUN_00410590(local_104,local_1c);
      thunk_FUN_00498400(local_dc,local_bc,local_cc,local_40);
      thunk_FUN_00498400(local_a4,local_ec,local_104,local_38);
      thunk_FUN_00498400(local_94,local_dc,local_a4,local_34);
      iVar7 = *local_18;
      if (0 < iVar7) {
        thunk_FUN_004980a0(local_150,local_94);
        if ((*(byte *)(local_10 + 1) & 0x80) != 0) {
          pfVar13 = local_150;
          local_c = 4.2039e-45;
          do {
            iVar15 = 3;
            pfVar8 = pfVar13;
            do {
              *pfVar8 = -*pfVar8;
              pfVar8 = pfVar8 + 1;
              iVar15 = iVar15 + -1;
            } while (iVar15 != 0);
            pfVar13 = pfVar13 + 4;
            local_c = (float)((int)local_c + -1);
          } while (local_c != 0.0);
        }
        fVar3 = (local_44[-2] - pfVar10[-2]) * local_40 + pfVar10[-2];
        local_80 = (local_44[-1] - pfVar10[-1]) * local_40 + pfVar10[-1];
        local_7c = (*local_44 - *pfVar10) * local_40 + *pfVar10;
        local_10c = (local_48[-1] - local_4c[-1]) * local_38 + local_4c[-1];
        local_108 = (*local_48 - *local_4c) * local_38 + *local_4c;
        local_58 = (((local_48[-2] - local_4c[-2]) * local_38 + local_4c[-2]) - fVar3) * local_34 +
                   fVar3 + pfVar12[-2];
        local_54 = (local_10c - local_80) * local_34 + local_80 + pfVar12[-1];
        local_50 = (local_108 - local_7c) * local_34 + local_7c + *pfVar12;
        thunk_FUN_0042cef0(local_150,&local_58);
        iVar6 = local_74;
        local_68 = pfVar12[-6];
        local_6c = pfVar12[-4];
        fVar3 = pfVar12[-3];
        DAT_00647e38 = (uint)ROUND(local_68 - _DAT_004ce1f4);
        uStack_f0 = 0;
        local_f4 = DAT_00647e38;
        local_30 = local_68 - (float)DAT_00647e38;
        iVar15 = *(int *)(*(int *)(param_1 + 0x38) + 0x24 + (int)pfVar12[-7] * 0x28);
        iVar4 = *(int *)(param_1 + 0x3c);
        if (DAT_00647e38 == *(int *)(*(int *)(param_1 + 0x38) + (int)pfVar12[-7] * 0x28) - 1U) {
          local_78 = (ushort *)
                     (*(int *)(param_1 + 0x44) + ((DAT_00647e38 + iVar15) * iVar4 + local_2c) * 0x14
                     );
          local_24 = (ushort *)(*(int *)(param_1 + 0x44) + (iVar4 * iVar15 + local_2c) * 0x14);
        }
        else {
          local_78 = (ushort *)
                     (*(int *)(param_1 + 0x44) + ((DAT_00647e38 + iVar15) * iVar4 + local_2c) * 0x14
                     );
          local_24 = local_78 + iVar4 * 10;
        }
        DAT_00647e38 = (uint)ROUND(local_6c - _DAT_004ce1f4);
        local_ac = DAT_00647e38;
        uStack_a8 = 0;
        piVar1 = (int *)(*(int *)(param_1 + 0x38) + (int)pfVar12[-5] * 0x28);
        iVar15 = piVar1[9];
        local_c = local_6c - (float)DAT_00647e38;
        iVar4 = *(int *)(param_1 + 0x3c);
        if (DAT_00647e38 == *piVar1 - 1U) {
          local_8 = (float *)(*(int *)(param_1 + 0x44) + (iVar4 * iVar15 + local_2c) * 0x14);
          puVar9 = (ushort *)
                   (*(int *)(param_1 + 0x44) + ((DAT_00647e38 + iVar15) * iVar4 + local_2c) * 0x14);
        }
        else {
          puVar9 = (ushort *)
                   (*(int *)(param_1 + 0x44) + ((DAT_00647e38 + iVar15) * iVar4 + local_2c) * 0x14);
          local_8 = (float *)(puVar9 + iVar4 * 10);
        }
        uVar2 = *local_24;
        uVar11 = *local_78 & 0x7fff;
        if ((local_30 == 0.0) && (local_c == 0.0)) {
          if (fVar3 == 0.0) {
            local_8 = (float *)(iVar7 + 1);
            pfVar12 = (float *)(uVar11 * iVar7 * 0x10 + (int)local_14[-8]);
            pfVar10 = local_4250;
            do {
              *pfVar10 = *pfVar12;
              pfVar10[1] = pfVar12[1];
              pfVar10[2] = pfVar12[2];
              pfVar10[3] = pfVar12[3];
              pfVar12 = pfVar12 + 4;
              local_8 = (float *)((int)local_8 + -1);
              pfVar10 = pfVar10 + 4;
            } while (local_8 != (float *)0x0);
            local_8 = (float *)0x0;
          }
          else {
            iVar15 = iVar7 + 1;
            pfVar10 = local_4250 + 2;
            pfVar12 = (float *)(uVar11 * iVar7 * 0x10 + (int)local_14[-8]);
            pfVar13 = (float *)((*puVar9 & 0x7fff) * iVar7 * 0x10 + (int)local_14[-8]);
            do {
              iVar15 = iVar15 + -1;
              pfVar10[-2] = (*pfVar13 - *pfVar12) * fVar3 + *pfVar12;
              pfVar10[-1] = (pfVar13[1] - pfVar12[1]) * fVar3 + pfVar12[1];
              *pfVar10 = (pfVar13[2] - pfVar12[2]) * fVar3 + pfVar12[2];
              pfVar10 = pfVar10 + 4;
              pfVar12 = pfVar12 + 4;
              pfVar13 = pfVar13 + 4;
            } while (iVar15 != 0);
          }
        }
        else {
          fVar5 = local_14[-8];
          local_24 = (ushort *)(iVar7 + 1);
          pfVar10 = local_4250 + 2;
          pfVar12 = (float *)(uVar11 * iVar7 * 0x10 + (int)local_14[-8]);
          pfVar13 = (float *)((*puVar9 & 0x7fff) * iVar7 * 0x10 + (int)fVar5);
          pfVar8 = (float *)((uVar2 & 0x7fff) * iVar7 * 0x10 + (int)fVar5);
          local_8 = (float *)((*(ushort *)local_8 & 0x7fff) * iVar7 * 0x10 + (int)fVar5);
          do {
            pfVar14 = local_8 + 4;
            fVar5 = (*pfVar8 - *pfVar12) * local_30 + *pfVar12;
            pfVar10[-2] = (((*local_8 - *pfVar13) * local_c + *pfVar13) - fVar5) * fVar3 + fVar5;
            fVar5 = (pfVar8[1] - pfVar12[1]) * local_30 + pfVar12[1];
            pfVar10[-1] = (((local_8[1] - pfVar13[1]) * local_c + pfVar13[1]) - fVar5) * fVar3 +
                          fVar5;
            fVar5 = (pfVar8[2] - pfVar12[2]) * local_30 + pfVar12[2];
            local_24 = (ushort *)((int)local_24 + -1);
            *pfVar10 = (((local_8[2] - pfVar13[2]) * local_c + pfVar13[2]) - fVar5) * fVar3 + fVar5;
            pfVar10 = pfVar10 + 4;
            pfVar12 = pfVar12 + 4;
            pfVar13 = pfVar13 + 4;
            pfVar8 = pfVar8 + 4;
            local_8 = pfVar14;
          } while (local_24 != (ushort *)0x0);
        }
        if (local_74 != 0) {
          thunk_FUN_0042cbd0(local_190,local_150,local_250);
          thunk_FUN_00494f00(iVar6,local_4250,local_190,iVar7);
          local_74 = iVar6 + iVar7 * 0x20;
        }
        iVar15 = local_64;
        if (local_64 != 0) {
          thunk_FUN_0042cbd0(local_190,local_150,local_1d0);
          thunk_FUN_00494e60(iVar15,local_4250,local_190,iVar7);
          local_64 = iVar15 + iVar7 * 0x10;
        }
        local_70 = local_70 + iVar7 * 0x10;
        local_3c = local_3c + iVar7 * 0x10;
        pfVar10 = pfStack_5c;
        pfVar12 = local_14;
      }
      local_10 = local_10 + 0x14;
      local_20 = local_20 + 0x14;
      local_44 = local_44 + 5;
      local_28 = local_28 + 0x14;
      local_4c = local_4c + 5;
      local_1c = local_1c + 0x14;
      pfVar10 = pfVar10 + 5;
      local_48 = local_48 + 5;
      local_18 = local_18 + 0x18;
      pfVar12 = pfVar12 + 0x18;
      local_2c = local_2c + 1;
    } while (local_2c < *(int *)(param_1 + 0x3c));
  }
  return 1;
}

