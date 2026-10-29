/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004079e0 reviewed_ilt_target_004079e0
 * Signature and identifiers may be inferred. Body: 004079e0-00407a3b
 * Decompiler message: 
 */

void reviewed_ilt_target_004079e0
               (float *param_1,float param_2,float param_3,float param_4,float param_5)

{
  if (1e-07 < ABS(param_3 * -1024.0)) {
    param_1[1] = param_1[1] -
                 -((param_2 * *param_1 + param_3 * param_1[1] + param_4 * param_1[2] + param_5) /
                  (param_3 * -1024.0)) * 1024.0;
    return;
  }
  param_1[1] = 0.0;
  return;
}

