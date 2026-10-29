/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401afa thunk_FUN_00487490
 * Signature and identifiers may be inferred. Body: 00401afa-00401afe
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00487490(float param_1)

{
  byte *pbVar1;
  int *piVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  float10 fVar8;
  float10 fVar9;
  float10 fVar10;
  float fVar11;
  
  iVar5 = (int)param_1;
  *(int *)((int)param_1 + 0x88) = *(int *)((int)param_1 + 0x88) + 1;
  puVar3 = *(undefined4 **)((int)param_1 + 0x14);
  fVar11 = _DAT_005ab284 - 6.0;
  *puVar3 = *(undefined4 *)((int)param_1 + 0x1c);
  fVar11 = fVar11 * 5.0;
  puVar3[1] = *(undefined4 *)((int)param_1 + 0x20);
  puVar3[2] = *(undefined4 *)((int)param_1 + 0x24);
  if (fVar11 < 1.0) {
    fVar11 = 1.0;
  }
  fVar8 = (float10)thunk_FUN_004991f0();
  piVar2 = (int *)((int)param_1 + 0x88);
  fVar8 = (float10)(fVar11 + 35.0) * (float10)0.125 * fVar8 + (float10)(fVar11 + 35.0);
  param_1 = (float)(fVar8 * (float10)1.7000000000000002 + (float10)32.0);
  if (*piVar2 < 0x113) {
    fVar9 = (float10)*piVar2;
    fVar10 = (float10)fsin(fVar9 * (float10)0.44857142857142857);
    param_1 = (float)(((fVar9 * (float10)0.0009090909090909091 + (float10)0.25) *
                       (fVar10 + (float10)1.0) * (float10)0.5 + (float10)0.5) * (float10)param_1);
  }
  if (48.0 <= param_1) {
    if (255.0 < param_1) {
      param_1 = 255.0;
    }
  }
  else {
    param_1 = 48.0;
  }
  iVar6 = *(int *)(*(int *)(iVar5 + 0x14) + 0x54);
  *(float *)(iVar6 + 0x1c) = (float)fVar8;
  *(float *)(iVar6 + 0x20) = (float)fVar8;
  puVar3 = *(undefined4 **)(*(int *)(iVar5 + 0x14) + 0x54);
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  iVar6 = __ftol();
  *(uint *)(*(int *)(*(int *)(iVar5 + 0x14) + 0x54) + 0x34) = iVar6 << 0x18 | 0xffffff;
  puVar3 = *(undefined4 **)(iVar5 + 0x14);
  iVar6 = puVar3[0x15];
  iVar7 = *(int *)(iVar5 + 0x88) << 6;
  *(undefined4 *)(iVar6 + 0xc) = *puVar3;
  *(undefined4 *)(iVar6 + 0x10) = puVar3[1];
  uVar4 = puVar3[2];
  *(short *)(iVar6 + 0x3c) = (short)iVar7;
  *(undefined2 *)(iVar6 + 0x38) = 0;
  *(undefined4 *)(iVar6 + 0x14) = uVar4;
  *(undefined2 *)(iVar6 + 0x3a) = 0;
  *(byte *)(iVar6 + 0x3f) = (iVar7 == -0x10000) << 4 | *(byte *)(iVar6 + 0x3f) & 0xef | 0xc;
  if (DAT_004dc854 != -1) {
    thunk_FUN_0049f7a0(DAT_004dc854,0.5 - (float)*(int *)(iVar5 + 0x88) * 0.0035714286,0);
    thunk_FUN_0049ea50(DAT_004dc854,&DAT_00578d24,0x44800000,0x44800000,0);
  }
  if ((0x113 < *(int *)(iVar5 + 0x88)) && (DAT_004dc854 != -1)) {
    DAT_004dc854 = -1;
  }
  if (DAT_004dc850 != -1) {
    thunk_FUN_0049f7f0(DAT_004dc850,param_1 * 0.0033333334 + 0.7,0);
    thunk_FUN_0049ea50(DAT_004dc850,&DAT_00578d24,0x44800000,0x44800000,0);
    if (*(int *)(iVar5 + 0x88) < 0x113) {
      fVar11 = (float)*(int *)(iVar5 + 0x88) * 0.0025454545 + 0.3;
    }
    else {
      fVar11 = param_1 * 0.001953125 + 0.5;
    }
    thunk_FUN_0049f750(DAT_004dc850,fVar11,0);
  }
  thunk_FUN_00486f50(*(undefined4 *)(*(int *)(iVar5 + 0x14) + 0xb4),iVar5 + 0x1c,iVar5 + 0x40,
                     param_1 * 0.015625 - 1.4);
  fVar11 = (float)(*(int *)(iVar5 + 0x88) * 4 + -0x40);
  if ((0.0 <= fVar11) && ((255.0 < fVar11 || (16.0 < fVar11)))) {
    pbVar1 = (byte *)(*(int *)(*(int *)(iVar5 + 0x14) + 0xb4) + 0x21);
    *pbVar1 = *pbVar1 | 1;
    return;
  }
  return;
}

