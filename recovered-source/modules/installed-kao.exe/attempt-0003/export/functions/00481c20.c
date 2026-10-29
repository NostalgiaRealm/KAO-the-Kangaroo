/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00481c20 FUN_00481c20
 * Signature and identifiers may be inferred. Body: 00481c20-00481d45
 * Decompiler message: 
 */

void FUN_00481c20(float *param_1,float *param_2)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int iVar9;
  float fVar10;
  float10 fVar11;
  
  param_1[0x12] = 0.0;
  iVar9 = (int)param_2[0xd] * 4;
  fVar8 = (float)iVar9;
  fVar10 = param_2[0xb];
  fVar2 = *param_2;
  fVar3 = param_2[8];
  fVar4 = param_2[10];
  fVar5 = param_2[2];
  fVar6 = param_2[1];
  fVar7 = param_2[7];
  *param_1 = fVar8 * param_2[9] * *param_2 + param_2[6];
  param_1[1] = (fVar8 * fVar4 - (float)(iVar9 * iVar9) * fVar5 * 0.5) * fVar6 + fVar7;
  param_1[2] = fVar8 * fVar10 * fVar2 + fVar3;
  pfVar1 = param_1 + 3;
  *pfVar1 = param_2[9];
  param_1[4] = param_2[10];
  param_1[5] = param_2[0xb];
  *pfVar1 = *pfVar1 * -0.01;
  param_1[4] = param_1[4] * -0.01;
  param_1[5] = param_1[5] * -0.01;
  param_1[6] = 0.0;
  param_1[7] = 0.05;
  param_1[8] = 0.0;
  thunk_FUN_004991f0();
  fVar10 = (float)__ftol();
  param_1[0x13] = fVar10;
  fVar11 = (float10)thunk_FUN_004991f0();
  param_1[0x11] = 1.2538606e-38;
  param_1[0xf] = (float)(fVar11 * (float10)0.5 + (float10)0.7);
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar10 = (float)thunk_FUN_00496250(param_2[0x13],DAT_0058cc00);
    param_1[0x15] = fVar10;
    *(undefined4 *)((int)fVar10 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
  }
  return;
}

