/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a2a30 reviewed_ilt_target_004a2a30
 * Signature and identifiers may be inferred. Body: 004a2a30-004a2a9a
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_004a2a30(float param_1)

{
  float *pfVar1;
  float *pfVar2;
  
  param_1 = param_1 + param_1;
  _DAT_005f5148 = _DAT_005f5148 + param_1;
  if (1024.0 < _DAT_005f5148) {
    param_1 = param_1 - 1024.0;
    _DAT_005f5148 = _DAT_005f5148 - 1024.0;
  }
  pfVar1 = (float *)&DAT_005f403c;
  do {
    pfVar2 = pfVar1 + 0xc;
    pfVar1[-1] = param_1 + pfVar1[-1];
    *pfVar1 = param_1 + *pfVar1;
    pfVar1[1] = param_1 + pfVar1[1];
    pfVar1[2] = param_1 + pfVar1[2];
    pfVar1 = pfVar2;
  } while (pfVar2 < &DAT_005f496c);
  return;
}

