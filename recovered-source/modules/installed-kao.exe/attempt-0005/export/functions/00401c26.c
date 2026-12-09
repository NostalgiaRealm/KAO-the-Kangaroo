/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401c26 thunk_FUN_00422dc0
 * Signature and identifiers may be inferred. Body: 00401c26-00401c2a
 * Decompiler message: 
 */

undefined4
thunk_FUN_00422dc0(float *param_1,float *param_2,float *param_3,float param_4,float param_5)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  ushort uVar8;
  
  fVar1 = *param_1 - *param_3;
  fVar6 = param_1[1] - param_3[1];
  fVar7 = param_1[2] - param_3[2];
  param_4 = param_4 / param_5;
  fVar2 = (*param_2 - *param_3) - fVar1;
  fVar5 = (param_2[1] - param_3[1]) - fVar6;
  fVar3 = (param_2[2] - param_3[2]) - fVar7;
  fVar4 = (fVar2 * fVar2 + fVar3 * fVar3) - fVar5 * fVar5 * param_4 * param_4;
  fVar3 = fVar1 * fVar2 + fVar7 * fVar3;
  fVar2 = fVar6 * fVar5 * param_4 * param_4;
  fVar2 = (fVar3 + fVar3) - (fVar2 + fVar2);
  fVar1 = (fVar1 * fVar1 + fVar7 * fVar7) - fVar6 * fVar6 * param_4 * param_4;
  if (fVar4 == 0.0) {
    if (fVar2 == 0.0) {
      return 0;
    }
    fVar1 = -(fVar1 / fVar2);
    if (fVar1 < 0.0) {
      return 0;
    }
    uVar8 = (ushort)(fVar1 < 1.0) << 8 | (ushort)(fVar1 == 1.0) << 0xe;
  }
  else {
    fVar1 = fVar2 * fVar2 - fVar1 * fVar4 * 4.0;
    if (fVar1 < 0.0) {
      return 0;
    }
    fVar1 = SQRT(fVar1);
    fVar3 = (-fVar2 - fVar1) / (fVar4 + fVar4);
    fVar1 = (fVar1 - fVar2) / (fVar4 + fVar4);
    if ((0.0 <= fVar3) && (fVar3 < 1.0)) {
      return 1;
    }
    if (fVar1 < 0.0) {
      return 0;
    }
    uVar8 = (ushort)(fVar1 < 1.0) << 8 | (ushort)(fVar1 == 1.0) << 0xe;
  }
  if (uVar8 == 0) {
    return 0;
  }
  return 1;
}

