/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402581 thunk_FUN_0046ec70
 * Signature and identifiers may be inferred. Body: 00402581-00402585
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0046ec70(float *param_1,float *param_2,float *param_3,float *param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  undefined1 uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  float *pfVar11;
  float *pfVar12;
  float *pfVar13;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  float10 fVar14;
  float10 extraout_ST0_01;
  float10 extraout_ST0_02;
  float10 extraout_ST1;
  float10 extraout_ST1_00;
  undefined4 uVar15;
  float fStack_10;
  float fStack_c;
  
  DAT_005b4594 = DAT_005b4594 + 1;
  uVar8 = ((uint)param_1[6] & 0xff) >> 5 & 1;
  uVar9 = (uint)param_2[6] & 0x20;
  if (uVar9 != 0) {
    uVar8 = uVar8 + 1;
  }
  uVar10 = (uint)param_3[6] & 0x20;
  if (uVar10 != 0) {
    uVar8 = uVar8 + 1;
  }
  if (uVar8 == 1) {
    pfVar11 = param_3;
    pfVar12 = param_2;
    pfVar13 = param_1;
    fVar1 = param_4[2];
    fVar2 = param_4[4];
    fVar3 = param_4[1];
    fStack_10 = param_4[3];
    if ((uVar9 == 0) &&
       (pfVar11 = param_2, pfVar12 = param_1, pfVar13 = param_3, fVar1 = *param_4,
       fVar2 = param_4[2], fVar3 = param_4[5], fStack_10 = param_4[1], uVar10 != 0)) {
      pfVar11 = param_1;
      pfVar12 = param_3;
      pfVar13 = param_2;
      fVar1 = param_4[4];
      fVar2 = *param_4;
      fVar3 = param_4[3];
      fStack_10 = param_4[5];
    }
    param_3 = (float *)fVar3;
    param_2 = (float *)fVar2;
    param_1 = (float *)fVar1;
    fVar1 = (DAT_004de7e8 - pfVar11[2]) / (pfVar12[2] - pfVar11[2]);
    DAT_0057cd08 = DAT_004de7e8;
    fVar2 = 1.0 / DAT_004de7e8;
    DAT_0057cd00 = ((*pfVar12 - *pfVar11) * fVar1 + *pfVar11) * fVar2 * _DAT_005b45a0 +
                   _DAT_005b45a8;
    DAT_0057cd04 = _DAT_005b45ac -
                   ((pfVar12[1] - pfVar11[1]) * fVar1 + pfVar11[1]) * fVar2 * _DAT_005b45a4;
    DAT_0057cd0c = fVar2;
    uVar7 = __ftol();
    DAT_0057cd18._0_3_ = CONCAT12(uVar7,DAT_0057cd18._0_2_);
    uVar7 = __ftol();
    DAT_0057cd18._0_2_ = CONCAT11(uVar7,DAT_0057cd18._0_1_);
    uVar7 = __ftol();
    DAT_0057cd18 = (float)CONCAT31(DAT_0057cd18._1_3_,uVar7);
    uVar7 = __ftol();
    DAT_0057cd18 = (float)CONCAT13(uVar7,DAT_0057cd18._0_3_);
    DAT_0057cd10 = (float)(((float10)(float)param_1 - (float10)(float)param_2) * extraout_ST0 +
                          (float10)(float)param_2);
    DAT_0057cd14 = (float)(((float10)fStack_10 - extraout_ST1) * extraout_ST0 + extraout_ST1);
    DAT_0057cd28 = pfVar11[2];
    DAT_0057cd2c = pfVar11[3];
    DAT_0057cd20 = pfVar11[4];
    DAT_0057cd24 = pfVar11[5];
    _DAT_0057cd38 = pfVar11[7];
    _DAT_0057cd30 = (float)param_2;
    _DAT_0057cd34 = (float)extraout_ST1;
    _DAT_0057cd48 = DAT_004de7e8;
    fVar1 = (DAT_004de7e8 - pfVar13[2]) / (pfVar12[2] - pfVar13[2]);
    _DAT_0057cd40 =
         ((*pfVar12 - *pfVar13) * fVar1 + *pfVar13) * fVar2 * _DAT_005b45a0 + _DAT_005b45a8;
    _DAT_0057cd44 =
         _DAT_005b45ac - ((pfVar12[1] - pfVar13[1]) * fVar1 + pfVar13[1]) * fVar2 * _DAT_005b45a4;
    _DAT_0057cd4c = fVar2;
    DAT_0057cd5a = __ftol();
    DAT_0057cd59 = __ftol();
    DAT_0057cd58 = __ftol();
    DAT_0057cd5b = __ftol();
    uVar15 = 4;
    fVar14 = ((float10)(float)param_1 - extraout_ST1_00) * extraout_ST0_00 + extraout_ST1_00;
    _DAT_0057cd54 =
         (float)(((float10)fStack_10 - (float10)(float)param_3) * extraout_ST0_00 +
                (float10)(float)param_3);
    _DAT_0057cd68 = pfVar13[2];
    _DAT_0057cd6c = pfVar13[3];
    _DAT_0057cd60 = pfVar13[4];
    _DAT_0057cd64 = pfVar13[5];
    _DAT_0057cd78 = pfVar13[7];
    _DAT_0057cd74 = (float)param_3;
    _DAT_0057cd70 = (float)extraout_ST1_00;
  }
  else {
    if (uVar8 != 2) {
      return;
    }
    fVar1 = param_4[1];
    fVar2 = param_4[3];
    fVar3 = param_4[5];
    pfVar11 = param_3;
    pfVar12 = param_2;
    pfVar13 = param_1;
    fVar4 = fVar2;
    fVar5 = param_4[4];
    fVar6 = param_4[2];
    fStack_10 = fVar3;
    fStack_c = fVar1;
    if ((uVar9 != 0) &&
       (pfVar11 = param_2, pfVar12 = param_1, pfVar13 = param_3, fVar4 = fVar1, fVar5 = param_4[2],
       fVar6 = *param_4, fStack_10 = fVar2, fStack_c = fVar3, uVar10 == 0)) {
      pfVar11 = param_1;
      pfVar12 = param_3;
      pfVar13 = param_2;
      fVar4 = fVar3;
      fVar5 = *param_4;
      fVar6 = param_4[4];
      fStack_10 = fVar1;
      fStack_c = fVar2;
    }
    param_3 = (float *)fVar6;
    param_2 = (float *)fVar5;
    param_1 = (float *)fVar4;
    DAT_0057cd08 = pfVar12[2];
    DAT_0057cd0c = pfVar12[3];
    DAT_0057cd00 = pfVar12[4];
    DAT_0057cd04 = pfVar12[5];
    DAT_0057cd18 = pfVar12[7];
    DAT_0057cd10 = (float)param_3;
    DAT_0057cd14 = (float)param_1;
    DAT_0057cd28 = DAT_004de7e8;
    fVar1 = (DAT_004de7e8 - pfVar11[2]) / (pfVar12[2] - pfVar11[2]);
    fVar2 = 1.0 / DAT_004de7e8;
    DAT_0057cd20 = ((*pfVar12 - *pfVar11) * fVar1 + *pfVar11) * fVar2 * _DAT_005b45a0 +
                   _DAT_005b45a8;
    DAT_0057cd24 = _DAT_005b45ac -
                   ((pfVar12[1] - pfVar11[1]) * fVar1 + pfVar11[1]) * fVar2 * _DAT_005b45a4;
    DAT_0057cd2c = fVar2;
    uVar7 = __ftol();
    _DAT_0057cd38 = CONCAT12(uVar7,_DAT_0057cd38);
    uVar7 = __ftol();
    _DAT_0057cd38 = CONCAT11(uVar7,DAT_0057cd38);
    uVar7 = __ftol();
    _DAT_0057cd38 = (float)CONCAT31(_DAT_0057cd39,uVar7);
    uVar7 = __ftol();
    _DAT_0057cd38 = (float)CONCAT13(uVar7,_DAT_0057cd38);
    _DAT_0057cd30 =
         (float)(((float10)(float)param_3 - (float10)(float)param_2) * extraout_ST0_01 +
                (float10)(float)param_2);
    _DAT_0057cd34 =
         (float)(((float10)(float)param_1 - (float10)fStack_10) * extraout_ST0_01 +
                (float10)fStack_10);
    _DAT_0057cd48 = DAT_004de7e8;
    fVar1 = (DAT_004de7e8 - pfVar13[2]) / (pfVar12[2] - pfVar13[2]);
    _DAT_0057cd40 =
         ((*pfVar12 - *pfVar13) * fVar1 + *pfVar13) * fVar2 * _DAT_005b45a0 + _DAT_005b45a8;
    _DAT_0057cd44 =
         _DAT_005b45ac - ((pfVar12[1] - pfVar13[1]) * fVar1 + pfVar13[1]) * fVar2 * _DAT_005b45a4;
    _DAT_0057cd4c = fVar2;
    DAT_0057cd5a = __ftol();
    DAT_0057cd59 = __ftol();
    DAT_0057cd58 = __ftol();
    DAT_0057cd5b = __ftol();
    uVar15 = 3;
    fVar14 = ((float10)(float)param_3 - extraout_ST0_02) * (float10)fVar1 + extraout_ST0_02;
    _DAT_0057cd54 = ((float)param_1 - fStack_c) * fVar1 + fStack_c;
  }
  _DAT_0057cd50 = (float)fVar14;
  thunk_FUN_0043a3f0(&DAT_0057cd00,uVar15);
  return;
}

