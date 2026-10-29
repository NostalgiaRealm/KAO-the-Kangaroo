// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401947

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00439e10(float *param_1,float *param_2,float *param_3,float param_4,int param_5)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  undefined1 uVar10;
  
  fVar1 = param_2[4];
  fVar2 = param_2[3];
  fVar3 = param_2[5];
  fVar4 = param_2[3];
  fVar5 = param_3[4];
  fVar6 = param_3[3];
  fVar7 = param_3[5];
  fVar8 = param_3[3];
  if ((param_5 == 4) || (param_5 == 8)) {
    *param_1 = (*param_3 - *param_2) * param_4 + *param_2;
    fVar9 = DAT_005265e8;
    if (param_5 == 4) {
      fVar9 = DAT_00528634;
    }
  }
  else {
    fVar9 = DAT_00528638;
    if (param_5 == 2) {
      fVar9 = DAT_00528630;
    }
    *param_1 = fVar9;
    fVar9 = (param_3[1] - param_2[1]) * param_4 + param_2[1];
  }
  param_1[1] = fVar9;
  fVar9 = (param_3[3] - param_2[3]) * param_4 + param_2[3];
  param_1[3] = fVar9;
  fVar9 = _DAT_004c707c / fVar9;
  param_1[2] = fVar9;
  param_1[4] = ((fVar5 * fVar6 - fVar1 * fVar2) * param_4 + fVar1 * fVar2) * fVar9;
  param_1[5] = ((fVar7 * fVar8 - fVar3 * fVar4) * param_4 + fVar3 * fVar4) * param_1[2];
  uVar10 = __ftol();
  *(undefined1 *)((int)param_1 + 0x1a) = uVar10;
  uVar10 = __ftol();
  *(undefined1 *)((int)param_1 + 0x19) = uVar10;
  uVar10 = __ftol();
  *(undefined1 *)(param_1 + 6) = uVar10;
  uVar10 = __ftol();
  *(undefined1 *)((int)param_1 + 0x1b) = uVar10;
  return;
}


