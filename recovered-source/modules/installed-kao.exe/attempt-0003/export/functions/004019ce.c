/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004019ce reviewed_ilt_target_004a0400
 * Signature and identifiers may be inferred. Body: 004019ce-004019d2
 * Decompiler message: 
 */

float10 reviewed_ilt_target_004a0400(float param_1,float param_2,float param_3,float param_4)

{
  float10 fVar1;
  
  if (param_4 <= param_3) {
    param_3 = param_4;
  }
  if (param_1 < param_2) {
    param_2 = param_1;
  }
  fVar1 = (float10)param_2;
  if ((float10)param_3 <= fVar1) {
    fVar1 = (float10)param_3;
  }
  return fVar1;
}

