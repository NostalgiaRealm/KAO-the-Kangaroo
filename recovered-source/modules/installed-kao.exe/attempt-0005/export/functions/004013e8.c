/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004013e8 thunk_FUN_004290c0
 * Signature and identifiers may be inferred. Body: 004013e8-004013ec
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004290c0(short *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  short sVar6;
  
  fVar1 = _DAT_00524944 * param_2[4] + _DAT_00524948 * param_2[8] + _DAT_00524940 * *param_2 +
          param_2[0xc];
  fVar4 = _DAT_00524940 * param_2[2] + _DAT_00524944 * param_2[6] + _DAT_00524948 * param_2[10] +
          param_2[0xe];
  fVar5 = (_DAT_004cf7a8 * param_2[4] + _DAT_004cf7ac * param_2[8] + _DAT_004cf7a4 * *param_2 +
          param_2[0xc]) - fVar1;
  fVar2 = (_DAT_004cf7a8 * param_2[5] + _DAT_004cf7ac * param_2[9] + _DAT_004cf7a4 * param_2[1] +
          param_2[0xd]) -
          (_DAT_00524944 * param_2[5] + _DAT_00524948 * param_2[9] + _DAT_00524940 * param_2[1] +
          param_2[0xd]);
  fVar3 = (_DAT_004cf7a4 * param_2[2] + _DAT_004cf7a8 * param_2[6] + _DAT_004cf7ac * param_2[10] +
          param_2[0xe]) - fVar4;
  if (SQRT(fVar2 * fVar2 + fVar3 * fVar3 + fVar5 * fVar5) <= 0.0) {
    *param_1 = 0;
  }
  else {
    FUN_004b3e20();
    sVar6 = __ftol();
    *param_1 = -0x4000 - sVar6;
  }
  fpatan(((float10)_DAT_004cf79c * (float10)param_2[4] +
          (float10)_DAT_004cf7a0 * (float10)param_2[8] + (float10)_DAT_004cf798 * (float10)*param_2
         + (float10)param_2[0xc]) - (float10)fVar1,
         (float10)(_DAT_004cf798 * param_2[2] +
                   _DAT_004cf79c * param_2[6] + _DAT_004cf7a0 * param_2[10] + param_2[0xe]) -
         (float10)fVar4);
  sVar6 = __ftol();
  param_1[2] = 0;
  param_1[1] = -0x4000 - sVar6;
  return;
}

