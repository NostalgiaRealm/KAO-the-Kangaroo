/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f68 thunk_FUN_004988d0
 * Signature and identifiers may be inferred. Body: 00402f68-00402f6c
 * Decompiler message: 
 */

void thunk_FUN_004988d0(float *param_1,float *param_2,float param_3)

{
  float fVar1;
  float10 fVar2;
  
  fVar1 = SQRT(param_2[2] * param_2[2] + param_2[1] * param_2[1] + *param_2 * *param_2);
  if (fVar1 == 0.0) {
    param_1[2] = 0.0;
    param_1[1] = 0.0;
    *param_1 = 0.0;
    param_1[3] = 1.0;
    return;
  }
  fVar2 = (float10)fsin((float10)param_3 * (float10)0.5);
  fVar2 = ((float10)1.0 / (float10)fVar1) * fVar2;
  *param_1 = (float)(fVar2 * (float10)*param_2);
  param_1[1] = (float)(fVar2 * (float10)param_2[1]);
  param_1[2] = (float)(fVar2 * (float10)param_2[2]);
  fVar2 = (float10)fcos((float10)param_3 * (float10)0.5);
  param_1[3] = (float)fVar2;
  return;
}

