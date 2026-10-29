/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00498bf0 FUN_00498bf0
 * Signature and identifiers may be inferred. Body: 00498bf0-00498c72
 * Decompiler message: 
 */

void FUN_00498bf0(float *param_1,undefined4 param_2,float *param_3)

{
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  undefined1 local_10 [12];
  float local_4;
  
  local_30 = -*param_3;
  local_2c = -param_3[1];
  local_24 = param_3[3];
  local_28 = -param_3[2];
  thunk_FUN_00498a30(&local_20,param_2,&local_30);
  thunk_FUN_00498a30(local_10,&local_30,&local_30);
  *param_1 = local_20 / local_4;
  param_1[1] = local_1c / local_4;
  param_1[2] = local_18 / local_4;
  param_1[3] = local_14 / local_4;
  return;
}

