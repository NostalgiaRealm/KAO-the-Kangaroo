/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00428490 FUN_00428490
 * Signature and identifiers may be inferred. Body: 00428490-00428508
 * Decompiler message: 
 */

float10 FUN_00428490(float param_1,float param_2,int param_3,float param_4,int param_5)

{
  float fVar1;
  
  if (param_5 == 0) {
    return (float10)param_1;
  }
  fVar1 = param_2 - param_1;
  if (param_5 < 1) {
    if (fVar1 < 0.0) {
      return (float10)param_3 * (float10)param_4 + (float10)param_1;
    }
    return (float10)param_1 - (float10)param_3 * (float10)param_4;
  }
  param_4 = (float)param_3 * param_4;
  if (ABS(fVar1) < param_4) {
    return (float10)param_2;
  }
  if (fVar1 < 0.0) {
    return (float10)param_1 - (float10)param_4;
  }
  return (float10)param_4 + (float10)param_1;
}

