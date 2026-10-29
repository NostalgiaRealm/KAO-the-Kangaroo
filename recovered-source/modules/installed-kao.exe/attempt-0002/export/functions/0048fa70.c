/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0048fa70 FUN_0048fa70
 * Signature and identifiers may be inferred. Body: 0048fa70-0048fb56
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048fa70(void)

{
  float fVar1;
  undefined4 local_c;
  float local_8;
  undefined4 local_4;
  
  thunk_FUN_00474910();
  fVar1 = _DAT_005ab284 * 0.125;
  if (fVar1 < 0.0) {
    fVar1 = 0.0;
  }
  if (1.0 < fVar1) {
    fVar1 = 1.0;
  }
  if (DAT_004dc850 != -1) {
    local_8 = DAT_00578d28 + 100.0;
    local_c = DAT_00578d24;
    local_4 = DAT_00578d2c;
    thunk_FUN_0049ea50(DAT_004dc850,&local_c,0x44800000,0x44800000,0,fVar1);
    thunk_FUN_0049f750(DAT_004dc850,(fVar1 + 1.0) * 0.5,0);
    thunk_FUN_0049f7f0(DAT_004dc850,fVar1 * 0.5 + 1.0,0);
  }
  return;
}

