/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402e6e thunk_FUN_00429330
 * Signature and identifiers may be inferred. Body: 00402e6e-00402e72
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00429330(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  short sVar5;
  int iVar6;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined4 uVar7;
  float fVar8;
  float fVar9;
  
  if (DAT_0055b1b4 == 0) {
    thunk_FUN_0042cad0(&DAT_0057d728);
    _DAT_0057d758 = _DAT_0057d758 - DAT_0057d768;
    _DAT_0057d75c = _DAT_0057d75c - DAT_0057d76c;
    _DAT_0057d760 = _DAT_0057d760 - DAT_0057d770;
    thunk_FUN_0042d230(&DAT_0057d728,CONCAT22(extraout_var,DAT_0057d774._2_2_));
    thunk_FUN_0042d0c0(&DAT_0057d728,CONCAT22(extraout_var_00,(short)DAT_0057d774));
    thunk_FUN_0042d3b0(&DAT_0057d728,CONCAT22(extraout_var_01,DAT_0057d778));
  }
  else {
    if ((DAT_005581dc == 0) || (uVar7 = DAT_005581e0, DAT_0055ace8 == 0)) {
      uVar7 = DAT_00557d3c;
    }
    iVar6 = thunk_FUN_0045c520();
    thunk_FUN_0042a370(&DAT_0057d728,&DAT_005247f8,0,uVar7,iVar6 == 0);
  }
  thunk_FUN_0042df00(&DAT_0057d728,&DAT_0057d728);
  thunk_FUN_0042e030(&DAT_0057d6e8,&DAT_0057d728);
  if (DAT_0055b1b4 != 0) {
    DAT_0057d768 = DAT_0057d718;
    DAT_0057d76c = DAT_0057d71c;
    DAT_0057d770 = DAT_0057d720;
    fVar1 = _DAT_0057d728 * _DAT_00524940 +
            _DAT_0057d738 * _DAT_00524944 + _DAT_0057d748 * _DAT_00524948 + _DAT_0057d758;
    fVar4 = _DAT_0057d730 * _DAT_00524940 +
            _DAT_0057d740 * _DAT_00524944 + _DAT_0057d750 * _DAT_00524948 + _DAT_0057d760;
    fVar9 = _DAT_0057d72c * _DAT_004cf7a4 +
            _DAT_004cf7a8 * _DAT_0057d73c + _DAT_004cf7ac * _DAT_0057d74c + _DAT_0057d75c;
    fVar8 = (_DAT_004cf7a4 * _DAT_0057d728 +
             _DAT_004cf7a8 * _DAT_0057d738 + _DAT_004cf7ac * _DAT_0057d748 + _DAT_0057d758) - fVar1;
    fVar2 = fVar9 - (_DAT_0057d72c * _DAT_00524940 +
                     _DAT_0057d73c * _DAT_00524944 + _DAT_0057d74c * _DAT_00524948 + _DAT_0057d75c);
    fVar3 = (_DAT_0057d730 * _DAT_004cf7a4 +
             _DAT_004cf7a8 * _DAT_0057d740 + _DAT_004cf7ac * _DAT_0057d750 + _DAT_0057d760) - fVar4;
    fVar3 = SQRT(fVar2 * fVar2 + fVar3 * fVar3 + fVar8 * fVar8);
    if (fVar3 <= 0.0) {
      DAT_0057d774._0_2_ = 0;
    }
    else {
      fVar9 = (1.0 / fVar3) * fVar2;
      FUN_004b3e20(fVar8,fVar9);
      sVar5 = __ftol();
      DAT_0057d774._0_2_ = -0x4000 - sVar5;
    }
    fVar2 = _DAT_0057d730 * _DAT_004cf798 +
            _DAT_004cf79c * _DAT_0057d740 + _DAT_004cf7a0 * _DAT_0057d750 + _DAT_0057d760;
    fpatan(((float10)_DAT_004cf798 * (float10)_DAT_0057d728 +
            (float10)_DAT_004cf79c * (float10)_DAT_0057d738 +
            (float10)_DAT_004cf7a0 * (float10)_DAT_0057d748 + (float10)_DAT_0057d758) -
           (float10)fVar1,(float10)fVar2 - (float10)fVar4);
    sVar5 = __ftol(fVar8,fVar9,fVar2);
    DAT_0057d778 = 0;
    DAT_0057d774._2_2_ = -0x4000 - sVar5;
  }
  thunk_FUN_0042df00(&DAT_0057d6e8,&DAT_0057d6e8);
  return;
}

