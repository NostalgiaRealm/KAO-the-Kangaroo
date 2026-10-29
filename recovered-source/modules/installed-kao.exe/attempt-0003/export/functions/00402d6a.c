/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d6a thunk_FUN_004a6260
 * Signature and identifiers may be inferred. Body: 00402d6a-00402d6e
 * Decompiler message: 
 */

undefined4 thunk_FUN_004a6260(float *param_1,float *param_2,float *param_3)

{
  if ((((*param_2 <= *param_1) && (*param_1 <= *param_3)) && (param_2[2] <= param_1[2])) &&
     (param_1[2] <= param_3[2])) {
    return 1;
  }
  return 0;
}

