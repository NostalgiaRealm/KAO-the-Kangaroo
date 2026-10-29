// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004860b0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004860b0(uint *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 uVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  undefined2 extraout_var;
  float *pfVar10;
  float *pfVar11;
  float10 fVar12;
  float10 fVar13;
  float fStack_114;
  float fStack_110;
  uint uStack_108;
  float afStack_f8 [4];
  float fStack_e8;
  float fStack_e4;
  float fStack_e0;
  float fStack_dc;
  float fStack_d8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  uint uStack_90;
  undefined4 uStack_8c;
  float fStack_88;
  float fStack_84;
  float fStack_80;
  double dStack_7c;
  undefined4 uStack_6c;
  float afStack_68 [26];
  
  uVar3 = param_1[0x28];
  param_1[0x22] = param_1[0x22] + 1;
  if ((&DAT_0058d5c0)[uVar3 * 0x38] != 0) {
    pfVar10 = (float *)(&DAT_0058d5c4 + uVar3 * 0xe0);
    pfVar11 = afStack_f8;
    for (iVar9 = 0x1a; iVar9 != 0; iVar9 = iVar9 + -1) {
      *pfVar11 = *pfVar10;
      pfVar10 = pfVar10 + 1;
      pfVar11 = pfVar11 + 1;
    }
  }
  pfVar10 = (float *)param_1[5];
  uStack_bc = 0;
  uStack_b8 = 0;
  uStack_b4 = 0x909090;
  fVar5 = afStack_f8[0] - *pfVar10;
  fStack_114 = afStack_f8[1] - pfVar10[1];
  fStack_110 = afStack_f8[2] - pfVar10[2];
  fVar6 = SQRT(fStack_114 * fStack_114 + fVar5 * fVar5 + fStack_110 * fStack_110);
  if (_DAT_004c7084 < fVar6) {
    fVar6 = _DAT_004c707c / fVar6;
    fVar5 = fVar5 * fVar6;
    fStack_114 = fVar6 * fStack_114;
    fStack_110 = fStack_110 * fVar6;
  }
  afStack_f8[0] = fVar5 * _DAT_004c7134 + *pfVar10;
  afStack_f8[1] = pfVar10[1] + fStack_114 * _DAT_004c7134;
  afStack_f8[2] = pfVar10[2] + fStack_110 * _DAT_004c7134;
  pfVar10 = afStack_f8;
  pfVar11 = afStack_68;
  for (iVar9 = 0x1a; iVar9 != 0; iVar9 = iVar9 + -1) {
    *pfVar11 = *pfVar10;
    pfVar10 = pfVar10 + 1;
    pfVar11 = pfVar11 + 1;
  }
  if ((&DAT_0058d5c0)[uVar3 * 0x38] == 0) {
    thunk_FUN_0042ebd0(s_chuj____i_004ddfb4,uVar3);
  }
  uVar8 = (&DAT_0058d610)[uVar3 * 0x38];
  pfVar10 = afStack_68;
  pfVar11 = (float *)(&DAT_0058d5c4 + uVar3 * 0xe0);
  for (iVar9 = 0x1a; iVar9 != 0; iVar9 = iVar9 + -1) {
    *pfVar11 = *pfVar10;
    pfVar10 = pfVar10 + 1;
    pfVar11 = pfVar11 + 1;
  }
  (&DAT_0058d610)[uVar3 * 0x38] = uVar8;
  thunk_FUN_0049f7f0(param_1[0x27],
                     (float)_DAT_004c7070 - (float)(int)param_1[0x22] * (float)_DAT_004c7ba0,0);
  uStack_108 = 0;
  if (*param_1 != 0) {
    fVar12 = (float10)fsin((float10)_DAT_004c7b90);
    iVar9 = 0;
    dStack_7c = (double)((float10)_DAT_004c7070 / fVar12);
    while( true ) {
      pfVar10 = (float *)(param_1[5] + iVar9);
      *pfVar10 = pfVar10[3] + *pfVar10;
      pfVar10[1] = pfVar10[4] + pfVar10[1];
      pfVar10[2] = pfVar10[5] + pfVar10[2];
      thunk_FUN_00478eb0(pfVar10 + 3,pfVar10 + 3,pfVar10 + 6);
      pfVar10[0x12] = (float)((int)pfVar10[0x12] + 1);
      iVar7 = param_1[5] + iVar9;
      fVar12 = (float10)*(int *)(param_1[5] + 0x48 + iVar9) / (float10)*(int *)(iVar7 + 0x4c);
      fVar13 = (float10)fsin(fVar12 * (float10)_DAT_004c7b80 + (float10)_DAT_004c7b90);
      *(float *)(iVar7 + 4) =
           (float)(((float10)(float)param_1[0xb] - (float10)(float)param_1[0xe]) * fVar13 *
                   (float10)dStack_7c + (float10)(float)param_1[0xe]);
      thunk_FUN_0049ea50(param_1[0x27],param_1[5] + iVar9,0x43000000,0x44fa0000,0);
      thunk_FUN_0049f750(param_1[0x27],(float)fVar12,0);
      fStack_88 = DAT_00578d24 - *(float *)(param_1[5] + iVar9);
      iVar7 = param_1[5] + iVar9;
      fStack_84 = (DAT_00578d28 + _DAT_004c7118) - *(float *)(iVar7 + 4);
      fStack_80 = DAT_00578d2c - *(float *)(iVar7 + 8);
      fVar5 = *(float *)(iVar7 + 0x3c) + _DAT_004c776c;
      fVar12 = (float10)thunk_FUN_00427fe0(&fStack_88);
      if (((fVar12 <= (float10)(fVar5 * fVar5)) && (param_1[0x16] != 0)) &&
         (iVar7 = thunk_FUN_00463690(CONCAT22(extraout_var,DAT_00578d1c._2_2_),0x14,0), iVar7 != 0))
      {
        *(undefined4 *)(param_1[5] + iVar9 + 0x48) = *(undefined4 *)(param_1[5] + 0x4c + iVar9);
      }
      puVar1 = (undefined4 *)(param_1[5] + iVar9);
      if ((int)puVar1[0x13] <= *(int *)(param_1[5] + 0x48 + iVar9)) break;
      uVar8 = *puVar1;
      uVar4 = puVar1[1];
      uStack_6c = puVar1[2];
      if (param_1[0x17] == 1) {
        uStack_90 = param_1[0x15];
        uStack_8c = 0;
      }
      uVar2 = puVar1[0xf];
      iVar7 = puVar1[0x15];
      *(undefined4 *)(iVar7 + 0x1c) = uVar2;
      *(undefined4 *)(iVar7 + 0x20) = uVar2;
      puVar1 = *(undefined4 **)(param_1[5] + 0x54 + iVar9);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      iVar7 = *(int *)(param_1[5] + 0x54 + iVar9);
      *(undefined2 *)(iVar7 + 0x38) = 0;
      *(undefined2 *)(iVar7 + 0x3a) = 0;
      *(undefined2 *)(iVar7 + 0x3c) = 0;
      *(undefined4 *)(iVar7 + 0xc) = uVar8;
      *(undefined4 *)(iVar7 + 0x10) = uVar4;
      *(undefined4 *)(iVar7 + 0x14) = uStack_6c;
      *(byte *)(iVar7 + 0x3f) = *(byte *)(iVar7 + 0x3f) | 0x1c;
      iVar7 = __ftol();
      iVar9 = iVar9 + 0x60;
      *(uint *)(*(int *)((param_1[5] - 0xc) + iVar9) + 0x34) = iVar7 << 0x18 | 0xffffff;
      uStack_108 = uStack_108 + 1;
      if (*param_1 <= uStack_108) {
        return;
      }
    }
    pfVar10 = (float *)(uStack_108 * 0x60 + param_1[5]);
    afStack_f8[3] = *pfVar10 - _DAT_004c7118;
    fStack_e8 = pfVar10[1] - _DAT_004c7118;
    uStack_bc = 0;
    uStack_b8 = 3;
    uStack_c0 = 0;
    uStack_c4 = 0;
    uStack_b0 = 0;
    fStack_e4 = pfVar10[2] - _DAT_004c7118;
    fStack_e0 = *pfVar10 + _DAT_004c7118;
    fStack_dc = pfVar10[1] + _DAT_004c7118;
    fStack_d8 = pfVar10[2] + _DAT_004c7118;
    FUN_00477a10(0x1e,afStack_f8,0);
    thunk_FUN_004790a0(param_1,1);
    uVar8 = thunk_FUN_0049e5c0(s_engine_xplode_004de124,1,&fStack_e0,0x44160000,0x44bb8000,0,0);
    thunk_FUN_0049e620(uVar8);
  }
  return;
}


