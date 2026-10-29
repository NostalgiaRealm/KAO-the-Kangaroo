/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00466800 FUN_00466800
 * Signature and identifiers may be inferred. Body: 00466800-0046682c
 * Decompiler message: 
 */

void FUN_00466800(float *param_1,double param_2,float *param_3)

{
  *param_1 = *param_3 * (float)param_2 + *param_1;
  param_1[1] = param_3[1] * (float)param_2 + param_1[1];
  param_1[2] = param_3[2] * (float)param_2 + param_1[2];
  return;
}

