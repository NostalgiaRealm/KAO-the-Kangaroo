// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040185c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00472040(ushort param_1)

{
  float fVar1;
  
  if (param_1 == 0) {
    fVar1 = SQRT((float)_DAT_004c7858);
    DAT_0057d6b4 = 0;
    DAT_0057d6c4 = 0;
    _DAT_0057d6d4 = 0;
    _DAT_0057d6e4 = 0;
    DAT_0057d6a8 = _DAT_004c7084 / fVar1;
    DAT_0057d6ac = _DAT_004c7854 / fVar1;
    DAT_0057d6b0 = _DAT_004c7850 / fVar1;
    DAT_0057d6b8 = _DAT_004c7084 / fVar1;
    DAT_0057d6bc = _DAT_004c784c / fVar1;
    DAT_0057d6c0 = _DAT_004c7850 / fVar1;
    fVar1 = SQRT((float)_DAT_004c7840);
    _DAT_0057d6c8 = _DAT_004c7854 / fVar1;
    _DAT_0057d6cc = _DAT_004c7084 / fVar1;
    _DAT_0057d6d0 = _DAT_004c784c / fVar1;
    _DAT_0057d6d8 = _DAT_004c784c / fVar1;
    _DAT_0057d6dc = _DAT_004c7084 / fVar1;
    _DAT_0057d6e0 = _DAT_004c784c / fVar1;
    return;
  }
  DAT_0057d6a8 = 0.0;
  DAT_0057d6ac = (float)(&DAT_00628c7c)[param_1 >> 4];
  DAT_0057d6b4 = 0;
  DAT_0057d6b8 = 0.0;
  DAT_0057d6b0 = -(float)(&DAT_0062ac7c)[param_1 >> 4];
  DAT_0057d6bc = -(float)(&DAT_00628c7c)[param_1 >> 4];
  DAT_0057d6c4 = 0;
  _DAT_0057d6cc = 0.0;
  DAT_0057d6c0 = -(float)(&DAT_0062ac7c)[param_1 >> 4];
  _DAT_0057d6d4 = 0;
  _DAT_0057d6dc = 0.0;
  _DAT_0057d6c8 = (float)(&DAT_00628c7c)[param_1 >> 4];
  _DAT_0057d6e4 = 0;
  _DAT_0057d6d0 = -(float)(&DAT_0062ac7c)[param_1 >> 4];
  _DAT_0057d6d8 = -(float)(&DAT_00628c7c)[param_1 >> 4];
  _DAT_0057d6e0 = -(float)(&DAT_0062ac7c)[param_1 >> 4];
  return;
}


