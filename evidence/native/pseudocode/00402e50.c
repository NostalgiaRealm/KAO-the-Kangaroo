// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402e50

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 thunk_FUN_0049ed10(float *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float10 fVar6;
  
  fVar6 = ((float10)*param_1 + (float10)*param_2) * (float10)_DAT_004c714c;
  fVar4 = (param_1[1] + param_2[1]) * _DAT_004c714c;
  fVar5 = (param_1[2] + param_2[2]) * _DAT_004c714c;
  fVar1 = (float)((float10)*param_2 - fVar6);
  fVar2 = param_2[1] - fVar4;
  fVar3 = param_2[2] - fVar5;
  fVar6 = ABS((float10)_DAT_005e7d20 - fVar6);
  fVar4 = ABS(_DAT_005e7d24 - fVar4);
  fVar5 = ABS(_DAT_005e7d28 - fVar5);
  if ((float10)fVar1 < fVar6) {
    if ((fVar4 < fVar2) && (fVar5 < fVar3)) {
      return fVar6 - (float10)fVar1;
    }
    if ((fVar2 < fVar4) && (fVar5 < fVar3)) {
      return SQRT((float10)(fVar4 - fVar2) * (float10)(fVar4 - fVar2) +
                  (fVar6 - (float10)fVar1) * (fVar6 - (float10)fVar1));
    }
    if ((fVar2 < fVar4) && (fVar3 < fVar5)) {
      return SQRT((float10)(fVar5 - fVar3) * (float10)(fVar5 - fVar3) +
                  (float10)(fVar4 - fVar2) * (float10)(fVar4 - fVar2) +
                  (fVar6 - (float10)fVar1) * (fVar6 - (float10)fVar1));
    }
    if ((fVar4 < fVar2) && (fVar3 < fVar5)) {
      return SQRT((float10)(fVar5 - fVar3) * (float10)(fVar5 - fVar3) +
                  (fVar6 - (float10)fVar1) * (fVar6 - (float10)fVar1));
    }
  }
  if (fVar6 < (float10)fVar1) {
    if ((fVar4 < fVar2) && (fVar5 < fVar3)) {
      return SQRT((float10)_DAT_004c7280);
    }
    if ((fVar2 < fVar4) && (fVar5 < fVar3)) {
      return SQRT(((float10)fVar4 - (float10)fVar2) * ((float10)fVar4 - (float10)fVar2));
    }
    if ((fVar2 < fVar4) && (fVar3 < fVar5)) {
      return SQRT(((float10)fVar5 - (float10)fVar3) * ((float10)fVar5 - (float10)fVar3) +
                  ((float10)fVar4 - (float10)fVar2) * ((float10)fVar4 - (float10)fVar2));
    }
    if ((fVar4 < fVar2) && (fVar3 < fVar5)) {
      return SQRT(((float10)fVar5 - (float10)fVar3) * ((float10)fVar5 - (float10)fVar3));
    }
  }
  return (float10)_DAT_004c7084;
}


