// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00481c20

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00481c20(float *param_1,float *param_2)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float10 fVar8;
  float fVar9;
  float fVar10;
  int iVar11;
  float fVar12;
  float10 fVar13;
  
  param_1[0x12] = 0.0;
  iVar11 = (int)param_2[0xd] * 4;
  fVar9 = (float)iVar11;
  fVar12 = param_2[0xb];
  fVar2 = *param_2;
  fVar3 = param_2[8];
  fVar4 = param_2[10];
  fVar5 = param_2[2];
  fVar10 = (float)_DAT_004c7108;
  fVar6 = param_2[1];
  fVar7 = param_2[7];
  *param_1 = fVar9 * param_2[9] * *param_2 + param_2[6];
  param_1[1] = (fVar9 * fVar4 - (float)(iVar11 * iVar11) * fVar5 * fVar10) * fVar6 + fVar7;
  param_1[2] = fVar9 * fVar12 * fVar2 + fVar3;
  pfVar1 = param_1 + 3;
  *pfVar1 = param_2[9];
  param_1[4] = param_2[10];
  param_1[5] = param_2[0xb];
  *pfVar1 = *pfVar1 * _DAT_004c7a9c;
  param_1[4] = param_1[4] * _DAT_004c7a9c;
  param_1[5] = param_1[5] * _DAT_004c7a9c;
  param_1[6] = 0.0;
  param_1[7] = 0.05;
  param_1[8] = 0.0;
  thunk_FUN_004991f0();
  fVar12 = (float)__ftol();
  param_1[0x13] = fVar12;
  fVar13 = (float10)thunk_FUN_004991f0();
  fVar8 = (float10)_DAT_004c7108;
  param_1[0x11] = 1.2538606e-38;
  param_1[0xf] = (float)(fVar13 * fVar8 + (float10)_DAT_004c7440);
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar12 = (float)thunk_FUN_00496250(param_2[0x13],DAT_0058cc00);
    param_1[0x15] = fVar12;
    *(undefined4 *)((int)fVar12 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
  }
  return;
}


