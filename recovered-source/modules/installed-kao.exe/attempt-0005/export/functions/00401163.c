/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401163 thunk_FUN_00422c00
 * Signature and identifiers may be inferred. Body: 00401163-00401167
 * Decompiler message: 
 */

undefined4 thunk_FUN_00422c00(float *param_1,float *param_2,float *param_3,float param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  ushort uVar6;
  
  fVar1 = *param_1 - *param_3;
  fVar5 = param_1[2] - param_3[2];
  fVar2 = (*param_2 - *param_3) - fVar1;
  fVar4 = (param_2[2] - param_3[2]) - fVar5;
  fVar3 = fVar2 * fVar2 + fVar4 * fVar4;
  fVar2 = fVar1 * fVar2 + fVar5 * fVar4;
  fVar2 = fVar2 + fVar2;
  fVar1 = (fVar1 * fVar1 + fVar5 * fVar5) - param_4 * param_4;
  if (1e-09 <= ABS(fVar3)) {
    fVar1 = fVar2 * fVar2 - fVar1 * fVar3 * 4.0;
    if (fVar1 < 0.0) {
      return 0;
    }
    fVar1 = SQRT(fVar1);
    fVar4 = (-fVar2 - fVar1) / (fVar3 + fVar3);
    fVar1 = (fVar1 - fVar2) / (fVar3 + fVar3);
    if ((0.0 <= fVar4) && (fVar4 < 1.0)) {
      return 1;
    }
    if (fVar1 < 0.0) {
      return 0;
    }
    uVar6 = (ushort)(fVar1 < 1.0) << 8 | (ushort)(fVar1 == 1.0) << 0xe;
  }
  else {
    if (ABS(fVar2) < 1e-09) {
      return 0;
    }
    fVar1 = -(fVar1 / fVar2);
    if (fVar1 < 0.0) {
      return 0;
    }
    uVar6 = (ushort)(fVar1 < 1.0) << 8 | (ushort)(fVar1 == 1.0) << 0xe;
  }
  if (uVar6 == 0) {
    return 0;
  }
  return 1;
}

