/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00407a60 FUN_00407a60
 * Signature and identifiers may be inferred. Body: 00407a60-00407b17
 * Decompiler message: 
 */

undefined4 FUN_00407a60(float *param_1,float *param_2,float *param_3,float *param_4)

{
  undefined4 uVar1;
  float local_c;
  float local_8;
  float local_4;
  
  local_c = *param_4 - *param_3;
  local_8 = param_4[1] - param_3[1];
  local_4 = param_4[2] - param_3[2];
  uVar1 = __ftol();
  thunk_FUN_00466840(&local_c,&local_c,uVar1);
  if ((((*param_1 <= local_c) && (local_c <= *param_2)) && (param_1[1] <= local_8)) &&
     (((local_8 <= param_2[1] && (param_1[2] <= local_4)) && (local_4 <= param_2[2])))) {
    return 1;
  }
  return 0;
}

