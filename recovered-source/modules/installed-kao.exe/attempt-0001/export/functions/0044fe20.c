/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044fe20 FUN_0044fe20
 * Signature and identifiers may be inferred. Body: 0044fe20-0044fede
 * Decompiler message: 
 */

float10 FUN_0044fe20(float param_1,float param_2,float param_3)

{
  float fVar1;
  float10 fVar2;
  
  fVar1 = param_2 + param_3;
  if (fVar1 == 0.0) {
    return (float10)param_1;
  }
  if (1.0 < fVar1) {
    param_2 = param_2 / fVar1;
    param_3 = param_3 / fVar1;
  }
  fVar2 = (float10)1.0 / (((float10)2.0 - (float10)param_2) - (float10)param_3);
  if (param_1 < param_2) {
    return (fVar2 / (float10)param_2) * (float10)param_1 * (float10)param_1;
  }
  if (param_1 < 1.0 - param_3) {
    return (((float10)param_1 + (float10)param_1) - (float10)param_2) * fVar2;
  }
  return (float10)1.0 -
         (fVar2 / (float10)param_3) * ((float10)1.0 - (float10)param_1) *
         ((float10)1.0 - (float10)param_1);
}

