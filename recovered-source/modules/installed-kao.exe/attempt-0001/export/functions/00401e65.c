/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401e65 thunk_FUN_00407a60
 * Signature and identifiers may be inferred. Body: 00401e65-00401e69
 * Decompiler message: 
 */

undefined4 thunk_FUN_00407a60(float *param_1,float *param_2,float *param_3,float *param_4)

{
  undefined4 uVar1;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  fStack_c = *param_4 - *param_3;
  fStack_8 = param_4[1] - param_3[1];
  fStack_4 = param_4[2] - param_3[2];
  uVar1 = __ftol();
  thunk_FUN_00466840(&fStack_c,&fStack_c,uVar1);
  if ((((*param_1 <= fStack_c) && (fStack_c <= *param_2)) && (param_1[1] <= fStack_8)) &&
     (((fStack_8 <= param_2[1] && (param_1[2] <= fStack_4)) && (fStack_4 <= param_2[2])))) {
    return 1;
  }
  return 0;
}

