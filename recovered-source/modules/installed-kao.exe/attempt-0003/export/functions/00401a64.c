/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401a64 reviewed_ilt_target_00417440
 * Signature and identifiers may be inferred. Body: 00401a64-00401a68
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_00417440(int param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = *(float *)(param_1 + 0x60);
  fVar2 = *(float *)(param_1 + 100);
  fVar3 = *(float *)(param_1 + 0x68);
  *param_2 = _DAT_004cde7c * fVar1 + _DAT_004cde8c * fVar2 + _DAT_004cde9c * fVar3 + _DAT_004cdeac;
  param_2[1] = _DAT_004cde80 * fVar1 + _DAT_004cde90 * fVar2 + _DAT_004cdea0 * fVar3 + _DAT_004cdeb0
  ;
  param_2[2] = _DAT_004cde84 * fVar1 + _DAT_004cde94 * fVar2 + _DAT_004cdea4 * fVar3 + _DAT_004cdeb4
  ;
  fVar1 = *(float *)(param_1 + 0x6c);
  fVar2 = *(float *)(param_1 + 0x70);
  fVar3 = *(float *)(param_1 + 0x74);
  *param_3 = _DAT_004cde7c * fVar1 + _DAT_004cde8c * fVar2 + _DAT_004cde9c * fVar3 + _DAT_004cdeac;
  param_3[1] = _DAT_004cde80 * fVar1 + _DAT_004cde90 * fVar2 + _DAT_004cdea0 * fVar3 + _DAT_004cdeb0
  ;
  param_3[2] = _DAT_004cde84 * fVar1 + _DAT_004cde94 * fVar2 + _DAT_004cdea4 * fVar3 + _DAT_004cdeb4
  ;
  return;
}

