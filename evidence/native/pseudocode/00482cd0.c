// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00482cd0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00482cd0(uint *param_1)

{
  undefined4 *puVar1;
  float fVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float *pfVar9;
  int iVar10;
  undefined4 uVar11;
  int iVar12;
  int iVar13;
  float *pfVar14;
  float10 fVar15;
  float10 fVar16;
  undefined4 uStack_fc;
  float afStack_d0 [15];
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  float afStack_68 [26];
  
  param_1[0x22] = param_1[0x22] + 1;
  if (param_1[0x26] != 0xffffffff) {
    uVar3 = param_1[5];
    fVar15 = (float10)fsin(((float10)_DAT_004c7a68 / (float10)*(int *)(uVar3 + 0x4c)) *
                           (float10)*(int *)(uVar3 + 0x48));
    fVar2 = *(float *)(uVar3 + 0x3c);
    fVar16 = (float10)_DAT_004c7b18;
    thunk_FUN_00499f90(param_1[0x26],uVar3);
    uVar3 = *(uint *)(param_1[5] + 0x44);
    uStack_fc._2_1_ = (byte)(uVar3 >> 0x10);
    thunk_FUN_00499f20(param_1[0x26],(float)((ulonglong)uStack_fc._2_1_ << 1),
                       (float)((uVar3 >> 8 & 0xff) << 1),(float)((uVar3 & 0xff) << 1));
    thunk_FUN_00499f60(param_1[0x26],
                       (float)param_1[0x17] * (float)(fVar15 * (float10)fVar2 * fVar16) *
                       (float)_DAT_004c7108);
  }
  uVar3 = param_1[0x28];
  if ((&DAT_0058d5c0)[uVar3 * 0x38] != 0) {
    pfVar9 = (float *)(&DAT_0058d5c4 + uVar3 * 0xe0);
    pfVar14 = afStack_d0;
    for (iVar13 = 0x1a; iVar13 != 0; iVar13 = iVar13 + -1) {
      *pfVar14 = *pfVar9;
      pfVar9 = pfVar9 + 1;
      pfVar14 = pfVar14 + 1;
    }
  }
  pfVar9 = (float *)param_1[5];
  uStack_94 = 0;
  uStack_90 = 0;
  uStack_8c = 0xffffff;
  afStack_d0[0] = *pfVar9;
  afStack_d0[1] = pfVar9[1];
  afStack_d0[2] = pfVar9[2];
  pfVar9 = afStack_d0;
  pfVar14 = afStack_68;
  for (iVar13 = 0x1a; iVar13 != 0; iVar13 = iVar13 + -1) {
    *pfVar14 = *pfVar9;
    pfVar9 = pfVar9 + 1;
    pfVar14 = pfVar14 + 1;
  }
  if ((&DAT_0058d5c0)[uVar3 * 0x38] == 0) {
    thunk_FUN_0042ebd0(s_chuj____i_004ddfb4,uVar3);
  }
  uVar11 = (&DAT_0058d610)[uVar3 * 0x38];
  uStack_fc = 0;
  pfVar9 = afStack_68;
  pfVar14 = (float *)(&DAT_0058d5c4 + uVar3 * 0xe0);
  for (iVar13 = 0x1a; iVar13 != 0; iVar13 = iVar13 + -1) {
    *pfVar14 = *pfVar9;
    pfVar9 = pfVar9 + 1;
    pfVar14 = pfVar14 + 1;
  }
  (&DAT_0058d610)[uVar3 * 0x38] = uVar11;
  if (*param_1 != 0) {
    iVar13 = 0;
    do {
      pfVar9 = (float *)(iVar13 + param_1[5]);
      *pfVar9 = *pfVar9 + pfVar9[3];
      pfVar9[1] = pfVar9[4] + pfVar9[1];
      pfVar9[2] = pfVar9[5] + pfVar9[2];
      pfVar9[3] = pfVar9[3] + pfVar9[6];
      pfVar9[4] = pfVar9[4] + pfVar9[7];
      pfVar9[5] = pfVar9[5] + pfVar9[8];
      pfVar9[0x12] = (float)((int)pfVar9[0x12] + 1);
      iVar10 = param_1[5] + iVar13;
      fVar16 = (float10)fsin(((float10)*(int *)(iVar10 + 0x48) / (float10)*(int *)(iVar10 + 0x4c)) *
                             (float10)_DAT_004c7b10);
      *(float *)(iVar10 + 4) =
           (float)(fVar16 * (float10)*(float *)(iVar10 + 0x34) + (float10)(float)param_1[0xb]);
      fVar8 = DAT_00578d2c;
      fVar7 = DAT_00578d24;
      fVar6 = DAT_00578d28 + _DAT_004c7118;
      pfVar9 = (float *)(param_1[5] + iVar13);
      fVar2 = fVar6 - pfVar9[1];
      if ((((DAT_00578d24 - *pfVar9) * (DAT_00578d24 - *pfVar9) +
            fVar2 * fVar2 + (DAT_00578d2c - pfVar9[2]) * (DAT_00578d2c - pfVar9[2]) <=
            (pfVar9[0xf] + _DAT_004c776c) * (pfVar9[0xf] + _DAT_004c776c)) && (param_1[0x16] != 0))
         && (iVar10 = thunk_FUN_00463690(CONCAT22((short)((uint)DAT_00578d28 >> 0x10),
                                                  DAT_00578d1c._2_2_),0x14,0), iVar10 != 0)) {
        afStack_d0[0] = fVar7;
        afStack_d0[2] = fVar8;
        uStack_88 = 99;
        afStack_d0[1] = fVar6;
        FUN_00477a10(7,afStack_d0,0);
        param_1[0x16] = 0;
        uVar11 = thunk_FUN_0049e5c0(s_charact_rozen_004de104,0,&DAT_00578d24,0x44000000,0x44800000,0
                                    ,0);
        thunk_FUN_0049e620(uVar11);
      }
      uVar3 = param_1[5];
      if (*(int *)(iVar13 + 0x4c + uVar3) <= *(int *)(iVar13 + 0x48 + uVar3)) {
        if (param_1[0x19] != 0) {
          thunk_FUN_004790a0(param_1,1);
          return;
        }
        (*(code *)param_1[3])(iVar13 + uVar3,param_1 + 7);
      }
      puVar1 = (undefined4 *)(iVar13 + param_1[5]);
      uVar11 = *puVar1;
      uVar4 = puVar1[1];
      uVar5 = puVar1[2];
      fVar2 = (float)puVar1[0xf];
      fVar6 = (float)_DAT_004c7350;
      iVar10 = puVar1[0x15];
      *(float *)(iVar10 + 0x1c) = fVar2 * fVar6;
      *(float *)(iVar10 + 0x20) = fVar2 * fVar6;
      puVar1 = *(undefined4 **)(iVar13 + 0x54 + param_1[5]);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      thunk_FUN_004991f0();
      iVar12 = __ftol();
      iVar10 = *(int *)(iVar13 + 0x54 + param_1[5]);
      *(short *)(iVar10 + 0x3c) = (short)iVar12;
      *(undefined4 *)(iVar10 + 0xc) = uVar11;
      *(undefined2 *)(iVar10 + 0x38) = 0;
      *(undefined4 *)(iVar10 + 0x10) = uVar4;
      *(undefined4 *)(iVar10 + 0x14) = uVar5;
      *(undefined2 *)(iVar10 + 0x3a) = 0;
      *(byte *)(iVar10 + 0x3f) = (iVar12 == -0x10000) << 4 | *(byte *)(iVar10 + 0x3f) & 0xef | 0xc;
      iVar10 = __ftol();
      *(uint *)(*(int *)(iVar13 + 0x54 + param_1[5]) + 0x34) = iVar10 << 0x18 | 0xffffff;
      if (*(int *)(param_1[5] + iVar13 + 0x48) == *(int *)(param_1[5] + iVar13 + 0x4c) + -8) {
        uVar11 = thunk_FUN_0049e5c0(s_engine_lavaspark_004de0f0,0,param_1 + 10,0x44000000,0x44968000
                                    ,0,0);
        thunk_FUN_0049e620(uVar11);
      }
      uStack_fc = uStack_fc + 1;
      iVar13 = iVar13 + 0x60;
    } while (uStack_fc < *param_1);
    return;
  }
  return;
}


