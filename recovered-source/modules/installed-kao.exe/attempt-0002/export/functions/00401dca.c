/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401dca thunk_FUN_004a5800
 * Signature and identifiers may be inferred. Body: 00401dca-00401dce
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_004a5800(float *param_1,float param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  
  fVar1 = *param_1;
  fVar2 = param_1[1];
  fVar3 = param_1[2];
  fVar5 = _DAT_0057d728 * fVar1 + _DAT_0057d738 * fVar2 + _DAT_0057d748 * fVar3 + _DAT_0057d758;
  fVar4 = _DAT_0057d72c * fVar1 + _DAT_0057d73c * fVar2 + _DAT_0057d74c * fVar3 + _DAT_0057d75c;
  fVar1 = _DAT_0057d730 * fVar1 + _DAT_0057d740 * fVar2 + _DAT_0057d750 * fVar3 + _DAT_0057d760;
  if (fVar1 <= 16.0 - param_2) {
    return 0;
  }
  if (DAT_004de7e8 + param_2 <= fVar1) {
    return 0;
  }
  if (param_2 <= DAT_0057d6a8 * fVar5 + DAT_0057d6b0 * fVar1 + DAT_0057d6ac * fVar4 + DAT_0057d6b4)
  {
    return 0;
  }
  if (param_2 <= DAT_0057d6c0 * fVar1 + DAT_0057d6b8 * fVar5 + DAT_0057d6bc * fVar4 + DAT_0057d6c4)
  {
    return 0;
  }
  if (param_2 <=
      _DAT_0057d6d0 * fVar1 + _DAT_0057d6c8 * fVar5 + _DAT_0057d6cc * fVar4 + _DAT_0057d6d4) {
    return 0;
  }
  if (param_2 <=
      _DAT_0057d6e0 * fVar1 + _DAT_0057d6d8 * fVar5 + _DAT_0057d6dc * fVar4 + _DAT_0057d6e4) {
    return 0;
  }
  return 1;
}

