/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040262b thunk_FUN_00498fa0
 * Signature and identifiers may be inferred. Body: 0040262b-0040262f
 * Decompiler message: 
 */

void thunk_FUN_00498fa0(float *param_1,float *param_2)

{
  float10 fVar1;
  float10 fVar2;
  
  fVar1 = SQRT((float10)param_2[3] * (float10)param_2[3] +
               (float10)param_2[2] * (float10)param_2[2] +
               (float10)param_2[1] * (float10)param_2[1] + (float10)*param_2 * (float10)*param_2);
  if (fVar1 <= (float10)0.0) {
    fVar2 = (float10)1.0;
  }
  else {
    fVar2 = (float10)fsin(fVar1);
    fVar2 = fVar2 / fVar1;
  }
  *param_1 = (float)(fVar2 * (float10)*param_2);
  param_1[1] = (float)(fVar2 * (float10)param_2[1]);
  param_1[2] = (float)(fVar2 * (float10)param_2[2]);
  fVar1 = (float10)fcos(fVar1);
  param_1[3] = (float)fVar1;
  return;
}

