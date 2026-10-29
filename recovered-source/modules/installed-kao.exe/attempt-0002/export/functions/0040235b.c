/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040235b thunk_FUN_00498bf0
 * Signature and identifiers may be inferred. Body: 0040235b-0040235f
 * Decompiler message: 
 */

void thunk_FUN_00498bf0(float *param_1,undefined4 param_2,float *param_3)

{
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  undefined1 auStack_10 [12];
  float fStack_4;
  
  fStack_30 = -*param_3;
  fStack_2c = -param_3[1];
  fStack_24 = param_3[3];
  fStack_28 = -param_3[2];
  thunk_FUN_00498a30(&fStack_20,param_2,&fStack_30);
  thunk_FUN_00498a30(auStack_10,&fStack_30,&fStack_30);
  *param_1 = fStack_20 / fStack_4;
  param_1[1] = fStack_1c / fStack_4;
  param_1[2] = fStack_18 / fStack_4;
  param_1[3] = fStack_14 / fStack_4;
  return;
}

