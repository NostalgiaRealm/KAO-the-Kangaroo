// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401d02

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00450eb0(int param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  short sVar3;
  undefined2 uVar4;
  float10 fVar5;
  float10 fVar6;
  float10 extraout_ST0;
  float10 extraout_ST1;
  
  fVar5 = (float10)*param_3 - (float10)*param_2;
  fVar1 = param_3[1];
  fVar2 = param_2[1];
  fVar6 = (float10)param_3[2] - (float10)param_2[2];
  if ((*(int *)(param_1 + 0xc) != 0) &&
     (((float10)_DAT_004c73f0 < ABS(fVar5) || ((float10)_DAT_004c73f0 < ABS(fVar6))))) {
    fpatan(fVar5,fVar6);
    sVar3 = __ftol();
    *(short *)(param_1 + 0x3e) = -0x8000 - sVar3;
    fVar6 = extraout_ST0;
    fVar5 = extraout_ST1;
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    fVar6 = SQRT(fVar5 * fVar5 + fVar6 * fVar6);
    if ((ABS(fVar1 - fVar2) <= (float)_DAT_004c73f0) && (fVar6 <= (float10)_DAT_004c73f0)) {
      return;
    }
    fpatan((float10)(fVar1 - fVar2),fVar6);
    uVar4 = __ftol();
    *(undefined2 *)(param_1 + 0x3c) = uVar4;
    return;
  }
  return;
}


