// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040105f

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00470140(float *param_1,float *param_2,float *param_3,float *param_4)

{
  float *pfVar1;
  float *pfVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  undefined1 uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  float *pfVar14;
  float *pfVar15;
  float *pfVar16;
  float *pfVar17;
  float *pfVar18;
  float *pfVar19;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  float10 fVar20;
  float10 extraout_ST0_01;
  float10 extraout_ST0_02;
  float10 extraout_ST1;
  float10 extraout_ST1_00;
  undefined4 uVar21;
  float fStack_c;
  
  DAT_005b4590 = DAT_005b4590 + 1;
  uVar11 = ((uint)param_1[6] & 0xff) >> 4 & 1;
  uVar12 = (uint)param_2[6] & 0x10;
  if (uVar12 != 0) {
    uVar11 = uVar11 + 1;
  }
  uVar13 = (uint)param_3[6] & 0x10;
  if (uVar13 != 0) {
    uVar11 = uVar11 + 1;
  }
  if (uVar11 == 1) {
    fVar3 = *param_4;
    pfVar1 = param_4 + 4;
    pfVar2 = param_4 + 1;
    pfVar15 = param_4 + 2;
    pfVar17 = param_4 + 3;
    pfVar19 = param_4 + 5;
    pfVar14 = param_3;
    pfVar16 = param_2;
    pfVar18 = param_1;
    fVar4 = *pfVar17;
    fVar5 = *pfVar2;
    fVar6 = *pfVar15;
    param_4 = (float *)*pfVar1;
    if ((uVar12 == 0) &&
       (pfVar14 = param_2, pfVar16 = param_1, pfVar18 = param_3, fVar4 = *pfVar2, fVar5 = *pfVar19,
       fVar6 = fVar3, param_4 = (float *)*pfVar15, uVar13 != 0)) {
      pfVar14 = param_1;
      pfVar16 = param_3;
      pfVar18 = param_2;
      fVar4 = *pfVar19;
      fVar5 = *pfVar17;
      fVar6 = *pfVar1;
      param_4 = (float *)fVar3;
    }
    param_3 = (float *)fVar6;
    param_2 = (float *)fVar5;
    param_1 = (float *)fVar4;
    DAT_0057cd08 = 16.0;
    DAT_0057cd0c = 0.0625;
    fVar3 = (_DAT_004c7134 - pfVar14[2]) / (pfVar16[2] - pfVar14[2]);
    DAT_0057cd00 = ((*pfVar16 - *pfVar14) * fVar3 + *pfVar14) * _DAT_005b45a0 * _DAT_004c77dc +
                   _DAT_005b45a8;
    DAT_0057cd04 = _DAT_005b45ac -
                   ((pfVar16[1] - pfVar14[1]) * fVar3 + pfVar14[1]) * _DAT_005b45a4 * _DAT_004c77dc;
    uVar10 = __ftol();
    DAT_0057cd18._0_3_ = CONCAT12(uVar10,DAT_0057cd18._0_2_);
    uVar10 = __ftol();
    DAT_0057cd18._0_2_ = CONCAT11(uVar10,DAT_0057cd18._0_1_);
    uVar10 = __ftol();
    DAT_0057cd18 = (float)CONCAT31(DAT_0057cd18._1_3_,uVar10);
    uVar10 = __ftol();
    DAT_0057cd18 = (float)CONCAT13(uVar10,DAT_0057cd18._0_3_);
    DAT_0057cd10 = (float)(((float10)(float)param_3 - (float10)(float)param_4) * extraout_ST0 +
                          (float10)(float)param_4);
    DAT_0057cd14 = (float)(((float10)(float)param_1 - extraout_ST1) * extraout_ST0 + extraout_ST1);
    DAT_0057cd28 = pfVar14[2];
    DAT_0057cd2c = pfVar14[3];
    DAT_0057cd20 = pfVar14[4];
    DAT_0057cd24 = pfVar14[5];
    _DAT_0057cd38 = pfVar14[7];
    _DAT_0057cd30 = (float)param_4;
    _DAT_0057cd34 = (float)extraout_ST1;
    _DAT_0057cd48 = 0x41800000;
    _DAT_0057cd4c = 0x3d800000;
    fVar3 = (_DAT_004c7134 - pfVar18[2]) / (pfVar16[2] - pfVar18[2]);
    _DAT_0057cd40 =
         ((*pfVar16 - *pfVar18) * fVar3 + *pfVar18) * _DAT_005b45a0 * _DAT_004c77dc + _DAT_005b45a8;
    _DAT_0057cd44 =
         _DAT_005b45ac -
         ((pfVar16[1] - pfVar18[1]) * fVar3 + pfVar18[1]) * _DAT_005b45a4 * _DAT_004c77dc;
    DAT_0057cd5a = __ftol();
    DAT_0057cd59 = __ftol();
    DAT_0057cd58 = __ftol();
    DAT_0057cd5b = __ftol();
    uVar21 = 4;
    fVar20 = ((float10)(float)param_3 - extraout_ST1_00) * extraout_ST0_00 + extraout_ST1_00;
    _DAT_0057cd54 =
         (float)(((float10)(float)param_1 - (float10)(float)param_2) * extraout_ST0_00 +
                (float10)(float)param_2);
    _DAT_0057cd68 = pfVar18[2];
    _DAT_0057cd6c = pfVar18[3];
    _DAT_0057cd60 = pfVar18[4];
    _DAT_0057cd64 = pfVar18[5];
    _DAT_0057cd78 = pfVar18[7];
    _DAT_0057cd74 = (float)param_2;
    _DAT_0057cd70 = (float)extraout_ST1_00;
  }
  else {
    if (uVar11 != 2) {
      return;
    }
    fVar3 = *param_4;
    pfVar1 = param_4 + 4;
    fVar4 = param_4[1];
    pfVar2 = param_4 + 2;
    fVar5 = param_4[3];
    fVar6 = param_4[5];
    pfVar15 = param_3;
    pfVar17 = param_2;
    pfVar19 = param_1;
    fVar7 = fVar6;
    fVar8 = *pfVar2;
    fVar9 = fVar5;
    param_4 = (float *)*pfVar1;
    fStack_c = fVar4;
    if ((uVar12 != 0) &&
       (pfVar15 = param_2, pfVar17 = param_1, pfVar19 = param_3, fVar7 = fVar5, fVar8 = fVar3,
       fVar9 = fVar4, param_4 = (float *)*pfVar2, fStack_c = fVar6, uVar13 == 0)) {
      pfVar15 = param_1;
      pfVar17 = param_3;
      pfVar19 = param_2;
      fVar7 = fVar4;
      fVar8 = *pfVar1;
      fVar9 = fVar6;
      param_4 = (float *)fVar3;
      fStack_c = fVar5;
    }
    param_3 = (float *)fVar9;
    param_2 = (float *)fVar8;
    param_1 = (float *)fVar7;
    DAT_0057cd08 = pfVar17[2];
    DAT_0057cd0c = pfVar17[3];
    DAT_0057cd00 = pfVar17[4];
    DAT_0057cd04 = pfVar17[5];
    DAT_0057cd18 = pfVar17[7];
    DAT_0057cd10 = (float)param_2;
    DAT_0057cd14 = (float)param_3;
    DAT_0057cd28 = 16.0;
    DAT_0057cd2c = 0.0625;
    fVar3 = (_DAT_004c7134 - pfVar15[2]) / (pfVar17[2] - pfVar15[2]);
    DAT_0057cd20 = ((*pfVar17 - *pfVar15) * fVar3 + *pfVar15) * _DAT_005b45a0 * _DAT_004c77dc +
                   _DAT_005b45a8;
    DAT_0057cd24 = _DAT_005b45ac -
                   ((pfVar17[1] - pfVar15[1]) * fVar3 + pfVar15[1]) * _DAT_005b45a4 * _DAT_004c77dc;
    uVar10 = __ftol();
    _DAT_0057cd38 = CONCAT12(uVar10,_DAT_0057cd38);
    uVar10 = __ftol();
    _DAT_0057cd38 = CONCAT11(uVar10,DAT_0057cd38);
    uVar10 = __ftol();
    _DAT_0057cd38 = (float)CONCAT31(_DAT_0057cd39,uVar10);
    uVar10 = __ftol();
    _DAT_0057cd38 = (float)CONCAT13(uVar10,_DAT_0057cd38);
    _DAT_0057cd30 =
         (float)(((float10)(float)param_2 - (float10)(float)param_4) * extraout_ST0_01 +
                (float10)(float)param_4);
    _DAT_0057cd34 =
         (float)(((float10)(float)param_3 - (float10)(float)param_1) * extraout_ST0_01 +
                (float10)(float)param_1);
    _DAT_0057cd48 = 0x41800000;
    _DAT_0057cd4c = 0x3d800000;
    fVar3 = (_DAT_004c7134 - pfVar19[2]) / (pfVar17[2] - pfVar19[2]);
    _DAT_0057cd40 =
         ((*pfVar17 - *pfVar19) * fVar3 + *pfVar19) * _DAT_005b45a0 * _DAT_004c77dc + _DAT_005b45a8;
    _DAT_0057cd44 =
         _DAT_005b45ac -
         ((pfVar17[1] - pfVar19[1]) * fVar3 + pfVar19[1]) * _DAT_005b45a4 * _DAT_004c77dc;
    DAT_0057cd5a = __ftol();
    DAT_0057cd59 = __ftol();
    DAT_0057cd58 = __ftol();
    DAT_0057cd5b = __ftol();
    uVar21 = 3;
    fVar20 = ((float10)(float)param_2 - extraout_ST0_02) * (float10)fVar3 + extraout_ST0_02;
    _DAT_0057cd54 = ((float)param_3 - fStack_c) * fVar3 + fStack_c;
  }
  _DAT_0057cd50 = (float)fVar20;
  thunk_FUN_0043a3f0(&DAT_0057cd00,uVar21);
  return;
}


