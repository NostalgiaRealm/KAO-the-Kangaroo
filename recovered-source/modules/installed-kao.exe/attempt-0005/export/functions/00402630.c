/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402630 reviewed_ilt_target_0045e040
 * Signature and identifiers may be inferred. Body: 00402630-00402634
 * Decompiler message: 
 */

longlong reviewed_ilt_target_0045e040(float *param_1)

{
  float10 fVar1;
  
  fVar1 = (float10)fpatan((float10)*param_1,(float10)param_1[2]);
  return (longlong)ROUND(fVar1 * (float10)65536.0 * (float10)0.15915493866300567);
}

