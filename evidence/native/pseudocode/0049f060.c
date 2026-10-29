// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0049f060

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 FUN_0049f060(float param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int *piVar5;
  float10 fVar6;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  fVar4 = param_1;
  if (DAT_005e3564 != 0) {
    return (float10)_DAT_004c7084;
  }
  if ((*(uint *)((int)param_1 + 0x30) & 2) == 0) {
    if ((*(uint *)((int)param_1 + 0x30) & 4) == 0) {
      fVar6 = (float10)param_1;
    }
    else {
      fVar1 = *(float *)((int)param_1 + 4) - _DAT_005e7d20;
      fVar3 = *(float *)((int)param_1 + 8) - _DAT_005e7d24;
      fVar2 = *(float *)((int)param_1 + 0xc) - _DAT_005e7d28;
      fVar1 = SQRT(fVar1 * fVar1 + fVar3 * fVar3 + fVar2 * fVar2);
      if (*(float *)((int)param_1 + 0x28) < fVar1) {
        param_1 = ((float)_DAT_004c7070 -
                  (fVar1 - *(float *)((int)param_1 + 0x28)) /
                  (*(float *)((int)param_1 + 0x2c) - *(float *)((int)param_1 + 0x28))) *
                  *(float *)((int)param_1 + 0x44);
      }
      else {
        param_1 = *(float *)((int)param_1 + 0x44);
      }
      local_24 = *(float *)((int)fVar4 + 4) - _DAT_005e7d20;
      local_20 = *(float *)((int)fVar4 + 8) - _DAT_005e7d24;
      local_1c = *(float *)((int)fVar4 + 0xc) - _DAT_005e7d28;
      thunk_FUN_00466840(&local_24,&local_24,DAT_005e7d18);
      if ((local_1c < _DAT_004c7e1c) || (_DAT_004c7084 <= local_1c)) {
        if ((float)_DAT_004c7e10 <= local_1c) {
          fVar6 = (float10)param_1;
        }
        else {
          fVar6 = (float10)param_1 * (float10)_DAT_004c7230;
        }
      }
      else {
        fVar6 = ((float10)local_1c * (float10)_DAT_004c7020 + (float10)_DAT_004c7070) *
                (float10)param_1;
      }
      if (DAT_005e3564 == 0) {
        param_1 = 0.0;
        piVar5 = &DAT_005ccfb0;
        do {
          if (((piVar5[-4] != 0) && (*piVar5 == *(int *)((int)fVar4 + 0x3c))) &&
             ((float)_DAT_004c7470 < (float)piVar5[-3])) {
            param_1 = (float)((int)param_1 + 1);
          }
          piVar5 = piVar5 + 9;
        } while ((int)piVar5 < 0x5cd430);
      }
      else {
        param_1 = 0.0;
      }
      fVar6 = fVar6 * ((float10)_DAT_004c7070 - (float10)(int)param_1 * (float10)_DAT_004c7818);
    }
    if ((*(byte *)((int)fVar4 + 0x30) & 1) != 0) {
      local_c = *(float *)((int)fVar4 + 0x10);
      local_8 = *(float *)((int)fVar4 + 0x14);
      local_4 = *(float *)((int)fVar4 + 0x18);
      local_18 = *(float *)((int)fVar4 + 0x1c);
      local_14 = *(float *)((int)fVar4 + 0x20);
      local_10 = *(float *)((int)fVar4 + 0x24);
      if ((((local_c <= _DAT_005e7d20) && (_DAT_005e7d20 <= local_18)) &&
          ((local_8 <= _DAT_005e7d24 && ((_DAT_005e7d24 <= local_14 && (local_4 <= _DAT_005e7d28))))
          )) && (_DAT_005e7d28 <= local_10)) {
        return (float10)*(float *)((int)fVar4 + 0x44);
      }
      fVar6 = (float10)thunk_FUN_0049ed10(&local_c,&local_18);
      _DAT_005e7d14 = (float)fVar6;
      fVar6 = (float10)*(float *)((int)fVar4 + 0x2c) + (float10)_DAT_004c7e08;
      fVar6 = (fVar6 - (float10)_DAT_005e7d14) / fVar6;
    }
    return fVar6;
  }
  return (float10)*(float *)((int)param_1 + 0x44);
}


