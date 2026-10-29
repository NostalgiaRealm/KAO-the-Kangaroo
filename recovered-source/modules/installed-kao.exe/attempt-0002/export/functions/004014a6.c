/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004014a6 thunk_FUN_00478f30
 * Signature and identifiers may be inferred. Body: 004014a6-004014aa
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00478f30(void)

{
  float fVar1;
  int *piVar2;
  uint uVar3;
  
  if (DAT_00578de0 == 0) {
    fVar1 = _DAT_0057fdf4 - DAT_00578d24;
    _DAT_0057fdf4 = DAT_00578d24;
    _DAT_0057fdf8 = DAT_00578d28;
    _DAT_005ab284 =
         fVar1 * fVar1 +
         (DAT_00578d28 - DAT_00578d28) * (DAT_00578d28 - DAT_00578d28) +
         (_DAT_0057fdfc - DAT_00578d2c) * (_DAT_0057fdfc - DAT_00578d2c);
    _DAT_0057fdfc = DAT_00578d2c;
  }
  else {
    _DAT_0057fdf4 = _DAT_0057fdf4 - *(float *)(DAT_00578de0 + 0x178);
    fVar1 = *(float *)(DAT_00578de0 + 0x17c) - *(float *)(DAT_00578de0 + 0x17c);
    _DAT_0057fdfc = _DAT_0057fdfc - *(float *)(DAT_00578de0 + 0x180);
    _DAT_005ab284 = fVar1 * fVar1 + _DAT_0057fdf4 * _DAT_0057fdf4 + _DAT_0057fdfc * _DAT_0057fdfc;
    _DAT_0057fdf4 = *(float *)(DAT_00578de0 + 0x178);
    _DAT_0057fdf8 = *(float *)(DAT_00578de0 + 0x17c);
    _DAT_0057fdfc = *(float *)(DAT_00578de0 + 0x180);
  }
  _DAT_005ab284 = SQRT(_DAT_005ab284);
  if (DAT_005581d8 == 0) {
    uVar3 = 0;
    piVar2 = &DAT_0058d670;
    do {
      if ((piVar2[-0x2c] != 0) && (*piVar2 != 0)) {
        (*(code *)piVar2[-0x2e])(piVar2 + -0x32);
      }
      uVar3 = uVar3 + 1;
      piVar2 = piVar2 + 0x38;
    } while (uVar3 <= DAT_005ab27c);
  }
  return;
}

