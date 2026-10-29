/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401c3a thunk_FUN_00469b90
 * Signature and identifiers may be inferred. Body: 00401c3a-00401c3e
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00469b90(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = _DAT_0057e5a8 * 0.25;
  fVar3 = _DAT_0057e5ac * 0.25;
  fVar2 = _DAT_0057e5b0 * 0.25;
  if (0.25 < fVar3 * fVar3 + fVar1 * fVar1 + fVar2 * fVar2) {
    DAT_00578d24 = DAT_00578d24 + fVar1;
    DAT_00578d28 = DAT_00578d28 + fVar3;
    DAT_00578d2c = DAT_00578d2c + fVar2;
    return;
  }
  return;
}

