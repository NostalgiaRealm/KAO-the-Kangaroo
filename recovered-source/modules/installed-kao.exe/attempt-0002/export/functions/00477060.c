/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00477060 reviewed_ilt_target_00477060
 * Signature and identifiers may be inferred. Body: 00477060-00477140
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_00477060(void)

{
  float fVar1;
  float fVar2;
  
  if (DAT_00578de0 != 0) {
    _DAT_0057fdf4 = _DAT_0057fdf4 - *(float *)(DAT_00578de0 + 0x178);
    fVar1 = *(float *)(DAT_00578de0 + 0x17c) - *(float *)(DAT_00578de0 + 0x17c);
    _DAT_0057fdfc = _DAT_0057fdfc - *(float *)(DAT_00578de0 + 0x180);
    _DAT_005ab284 =
         SQRT(fVar1 * fVar1 + _DAT_0057fdf4 * _DAT_0057fdf4 + _DAT_0057fdfc * _DAT_0057fdfc);
    _DAT_0057fdf4 = *(float *)(DAT_00578de0 + 0x178);
    _DAT_0057fdf8 = (float)*(undefined4 *)(DAT_00578de0 + 0x17c);
    _DAT_0057fdfc = (float)*(undefined4 *)(DAT_00578de0 + 0x180);
    return;
  }
  fVar2 = _DAT_0057fdf4 - DAT_00578d24;
  _DAT_0057fdf4 = DAT_00578d24;
  _DAT_0057fdf8 = DAT_00578d28;
  fVar1 = _DAT_0057fdfc - DAT_00578d2c;
  _DAT_0057fdfc = DAT_00578d2c;
  _DAT_005ab284 =
       SQRT(fVar2 * fVar2 +
            (DAT_00578d28 - DAT_00578d28) * (DAT_00578d28 - DAT_00578d28) + fVar1 * fVar1);
  return;
}

