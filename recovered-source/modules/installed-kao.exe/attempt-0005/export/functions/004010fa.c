/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004010fa thunk_FUN_00496c30
 * Signature and identifiers may be inferred. Body: 004010fa-004010fe
 * Decompiler message: 
 */

void thunk_FUN_00496c30(int param_1,float *param_2,float *param_3)

{
  float fVar1;
  
  param_1 = param_1 * 0x50;
  if (*param_3 <= *param_2) {
    fVar1 = *param_3;
  }
  else {
    fVar1 = *param_2;
  }
  *(float *)(&DAT_005b4c08 + param_1) = fVar1;
  if (param_3[1] <= param_2[1]) {
    fVar1 = param_3[1];
  }
  else {
    fVar1 = param_2[1];
  }
  *(float *)(&DAT_005b4c0c + param_1) = fVar1;
  if (param_3[2] <= param_2[2]) {
    fVar1 = param_3[2];
  }
  else {
    fVar1 = param_2[2];
  }
  *(float *)(&DAT_005b4c10 + param_1) = fVar1;
  if (*param_2 <= *param_3) {
    fVar1 = *param_3;
  }
  else {
    fVar1 = *param_2;
  }
  *(float *)(&DAT_005b4c14 + param_1) = fVar1;
  if (param_2[1] <= param_3[1]) {
    fVar1 = param_3[1];
  }
  else {
    fVar1 = param_2[1];
  }
  *(float *)(&DAT_005b4c18 + param_1) = fVar1;
  if (param_3[2] < param_2[2]) {
    *(float *)(&DAT_005b4c1c + param_1) = param_2[2];
    return;
  }
  *(float *)(&DAT_005b4c1c + param_1) = param_3[2];
  return;
}

