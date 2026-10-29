/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401cd5 reviewed_ilt_target_00498d30
 * Signature and identifiers may be inferred. Body: 00401cd5-00401cd9
 * Decompiler message: 
 */

void reviewed_ilt_target_00498d30(float *param_1,float *param_2)

{
  float fVar1;
  uint uVar2;
  
  fVar1 = param_2[5] + param_2[10] + *param_2;
  if (0.0 <= fVar1) {
    fVar1 = SQRT(fVar1 + 1.0);
    param_1[3] = fVar1 * 0.5;
    fVar1 = 0.5 / fVar1;
    *param_1 = (param_2[9] - param_2[6]) * fVar1;
    param_1[1] = (param_2[2] - param_2[8]) * fVar1;
    param_1[2] = (param_2[4] - param_2[1]) * fVar1;
    return;
  }
  uVar2 = (uint)(*param_2 < param_2[5]);
  if (param_2[uVar2 * 5] < param_2[10]) {
    uVar2 = 2;
  }
  if (uVar2 == 0) {
    fVar1 = SQRT((*param_2 - (param_2[5] + param_2[10])) + 1.0);
    *param_1 = fVar1 * 0.5;
    fVar1 = 0.5 / fVar1;
    param_1[1] = (param_2[4] + param_2[1]) * fVar1;
    param_1[2] = (param_2[8] + param_2[2]) * fVar1;
    param_1[3] = (param_2[9] - param_2[6]) * fVar1;
  }
  else {
    if (uVar2 == 1) {
      fVar1 = SQRT((param_2[5] - (*param_2 + param_2[10])) + 1.0);
      param_1[1] = fVar1 * 0.5;
      fVar1 = 0.5 / fVar1;
      param_1[2] = (param_2[9] + param_2[6]) * fVar1;
      *param_1 = (param_2[4] + param_2[1]) * fVar1;
      param_1[3] = (param_2[2] - param_2[8]) * fVar1;
      return;
    }
    if (uVar2 == 2) {
      fVar1 = SQRT((param_2[10] - (param_2[5] + *param_2)) + 1.0);
      param_1[2] = fVar1 * 0.5;
      fVar1 = 0.5 / fVar1;
      *param_1 = (param_2[8] + param_2[2]) * fVar1;
      param_1[1] = (param_2[9] + param_2[6]) * fVar1;
      param_1[3] = (param_2[4] - param_2[1]) * fVar1;
      return;
    }
  }
  return;
}

