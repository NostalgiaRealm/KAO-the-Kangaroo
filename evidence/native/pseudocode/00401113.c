// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401113

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 thunk_FUN_0049f370(float param_1)

{
  uint uVar1;
  float10 fVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  if (DAT_005e3564 == 0) {
    uVar1 = *(uint *)((int)param_1 + 0x30);
    if ((uVar1 & 3) == 0) {
      if ((uVar1 & 4) == 0) {
        fVar2 = (float10)param_1;
      }
      else {
        fStack_c = *(float *)((int)param_1 + 4) - _DAT_005e7d20;
        fStack_8 = *(float *)((int)param_1 + 8) - _DAT_005e7d24;
        fStack_4 = *(float *)((int)param_1 + 0xc) - _DAT_005e7d28;
        thunk_FUN_00466840(&fStack_c,&fStack_c,CONCAT22((short)(uVar1 >> 0x10),DAT_005e7d18));
        fVar2 = ABS((float10)fStack_4);
        if ((float10)_DAT_004c72a0 <= SQRT(fVar2 * fVar2 + (float10)fStack_c * (float10)fStack_c)) {
          fVar2 = (float10)fpatan((float10)fStack_c,fVar2);
          if ((float10)_DAT_004c7e20 <= ABS(fVar2)) {
            if (fVar2 <= (float10)_DAT_004c7084) {
              fVar2 = fVar2 + (float10)_DAT_004c7e20;
            }
            else {
              fVar2 = fVar2 - (float10)_DAT_004c7e20;
            }
            fVar3 = (float10)*(float *)((int)param_1 + 4) - (float10)_DAT_005e7d20;
            fVar4 = (float10)*(float *)((int)param_1 + 8) - (float10)_DAT_005e7d24;
            fVar5 = (float10)*(float *)((int)param_1 + 0xc) - (float10)_DAT_005e7d28;
            fVar2 = -(((SQRT(fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5) /
                       (float10)*(float *)((int)param_1 + 0x2c)) * (float10)_DAT_004c77b0 +
                      (float10)_DAT_004c77e8) * fVar2 * (float10)_DAT_004c7388);
          }
          else {
            fVar2 = (float10)_DAT_004c7084;
          }
        }
        else {
          fVar2 = (float10)_DAT_004c7084;
        }
      }
      fVar2 = fVar2 + (float10)*(float *)((int)param_1 + 0x50);
      if ((float10)_DAT_004c7070 < fVar2) {
        fVar2 = (float10)_DAT_004c707c;
      }
      if (fVar2 < (float10)_DAT_004c77c0) {
        fVar2 = (float10)_DAT_004c7080;
      }
      _DAT_005e7d1c = (float)fVar2;
      return fVar2;
    }
  }
  return (float10)_DAT_004c7084;
}


