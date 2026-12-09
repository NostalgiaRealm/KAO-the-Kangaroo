/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401230 thunk_FUN_004920f0
 * Signature and identifiers may be inferred. Body: 00401230-00401234
 * Decompiler message: 
 */

undefined4 thunk_FUN_004920f0(float *param_1,float *param_2,float *param_3,float param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar1 = *param_2 - *param_1;
  fVar3 = param_2[1] - param_1[1];
  fVar2 = param_2[2] - param_1[2];
  fVar4 = fVar1 * fVar1 + fVar3 * fVar3 + fVar2 * fVar2;
  fVar6 = param_1[2] - param_3[2];
  fVar7 = param_1[1] - param_3[1];
  fVar5 = *param_1 - *param_3;
  fVar1 = fVar6 * fVar2 + fVar7 * fVar3 + fVar5 * fVar1;
  fVar1 = fVar1 + fVar1;
  fVar3 = fVar1 * fVar1 -
          ((fVar6 * fVar6 + fVar7 * fVar7 + fVar5 * fVar5) - param_4 * param_4) * fVar4 * 4.0;
  if (0.0 < fVar3) {
    fVar3 = SQRT(fVar3);
    fVar2 = (fVar3 - fVar1) / (fVar4 + fVar4);
    fVar1 = (-fVar1 - fVar3) / (fVar4 + fVar4);
    if ((0.0 < fVar2) && (fVar2 < 1.0)) {
      return 1;
    }
    if ((0.0 < fVar1) && (fVar1 < 1.0)) {
      return 1;
    }
  }
  return 0;
}

