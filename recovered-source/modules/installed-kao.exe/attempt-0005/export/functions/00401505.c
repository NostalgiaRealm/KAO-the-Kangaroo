/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401505 thunk_FUN_004964a0
 * Signature and identifiers may be inferred. Body: 00401505-00401509
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004964a0(int param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  
  param_1 = param_1 * 0xc0;
  fVar1 = *(float *)(&DAT_005b4638 + param_1);
  fVar2 = *(float *)(&DAT_005b463c + param_1);
  fVar3 = *(float *)(&DAT_005b4640 + param_1);
  *param_2 = _DAT_004cde7c * fVar1 + _DAT_004cde8c * fVar2 + _DAT_004cde9c * fVar3 + _DAT_004cdeac;
  param_2[1] = _DAT_004cde80 * fVar1 + _DAT_004cde90 * fVar2 + _DAT_004cdea0 * fVar3 + _DAT_004cdeb0
  ;
  param_2[2] = _DAT_004cde84 * fVar1 + _DAT_004cde94 * fVar2 + _DAT_004cdea4 * fVar3 + _DAT_004cdeb4
  ;
  fVar1 = *(float *)(&DAT_005b4644 + param_1);
  fVar2 = *(float *)(&DAT_005b4648 + param_1);
  fVar3 = *(float *)(&DAT_005b464c + param_1);
  *param_3 = _DAT_004cde7c * fVar1 + _DAT_004cde8c * fVar2 + _DAT_004cde9c * fVar3 + _DAT_004cdeac;
  param_3[1] = _DAT_004cde80 * fVar1 + _DAT_004cde90 * fVar2 + _DAT_004cdea0 * fVar3 + _DAT_004cdeb0
  ;
  param_3[2] = _DAT_004cde84 * fVar1 + _DAT_004cde94 * fVar2 + _DAT_004cdea4 * fVar3 + _DAT_004cdeb4
  ;
  return;
}

