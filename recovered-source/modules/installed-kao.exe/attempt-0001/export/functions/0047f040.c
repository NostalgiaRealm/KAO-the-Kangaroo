/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0047f040 FUN_0047f040
 * Signature and identifiers may be inferred. Body: 0047f040-0047f33f
 * Decompiler message: 
 */

void FUN_0047f040(uint *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  float fVar3;
  undefined4 uVar4;
  uint *puVar5;
  ushort uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  float10 fVar12;
  float10 fVar13;
  
  puVar5 = param_1;
  thunk_FUN_00499f90(param_1[0x26],param_1 + 10);
  fsin((float10)(int)param_1[0x22] * (float10)0.20933333333333334);
  uVar6 = __ftol();
  fsin(extraout_ST0 * (float10)0.10466666666666667);
  uVar6 = __ftol((float)uVar6);
  fsin(extraout_ST0_00 * (float10)0.052333333333333336);
  uVar6 = __ftol((float)uVar6);
  thunk_FUN_00499f20(param_1[0x26],(float)uVar6);
  fVar12 = (float10)fcos((float10)(int)param_1[0x22] * (float10)0.017444444444444446);
  thunk_FUN_00499f60(param_1[0x26],
                     (float)((float10)param_1[0x14] * (fVar12 + (float10)1.0 + (float10)1.0)));
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    thunk_FUN_0047ef60(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  param_1[0x22] = param_1[0x22] + 1;
  param_1[0x25] = param_1[0x25] + 1;
  param_1 = (uint *)((1.0 - (float)param_1[0x15] / (float)(int)param_1[0x14]) * 255.0 * 0.001953125
                    + 0.5);
  if ((float)param_1 < 0.0) {
    param_1 = (uint *)0x0;
  }
  if (1.0 < (float)param_1) {
    param_1 = (uint *)0x3f800000;
  }
  thunk_FUN_0049f750(puVar5[0x27],param_1,0);
  uVar10 = 0;
  if (*puVar5 != 0) {
    iVar7 = __ftol();
    iVar11 = 0;
    do {
      *(int *)(iVar11 + 0x48 + puVar5[5]) = *(int *)(iVar11 + 0x48 + puVar5[5]) + 1;
      puVar1 = (undefined4 *)(iVar11 + puVar5[5]);
      uVar2 = *puVar1;
      fVar3 = (float)puVar1[1];
      fVar12 = (float10)fcos((float10)*(int *)(iVar11 + 0x48 + puVar5[5]) *
                             (float10)(float)puVar1[0xf] * (float10)0.06977777777777779);
      uVar4 = puVar1[2];
      thunk_FUN_004991f0();
      iVar8 = __ftol();
      iVar9 = *(int *)(iVar11 + puVar5[5] + 0x54);
      fVar13 = (float10)fcos((float10)*(int *)(iVar11 + 0x48 + puVar5[5]) *
                             (float10)0.03488888888888889);
      *(short *)(iVar9 + 0x12) = (short)iVar8;
      *(undefined4 *)(iVar9 + 4) = uVar2;
      *(float *)(iVar9 + 8) = (float)((fVar12 + (float10)1.0) * (float10)64.0 + (float10)fVar3);
      *(undefined4 *)(iVar9 + 0xc) = uVar4;
      *(undefined2 *)(iVar9 + 0x10) = 0;
      *(undefined2 *)(iVar9 + 0x14) = 0;
      *(byte *)(iVar9 + 0x6d) = (iVar8 == -0x10000) << 4 | *(byte *)(iVar9 + 0x6d) & 0x87;
      *(float *)(iVar9 + 0x20) =
           (float)(((fVar13 + (float10)1.0) * (float10)0.125 + (float10)0.25) * (float10)1.5);
      iVar9 = puVar5[5] + iVar11;
      iVar11 = iVar11 + 0x60;
      uVar10 = uVar10 + 1;
      *(uint *)(*(int *)(iVar9 + 0x54) + 0x18) = *(uint *)(iVar9 + 0x44) & 0xffffff | iVar7 << 0x18;
    } while (uVar10 < *puVar5);
  }
  if ((puVar5[0x19] != 0) &&
     (uVar10 = puVar5[0x15], puVar5[0x15] = uVar10 + 1, puVar5[0x14] < uVar10 + 1)) {
    thunk_FUN_004790a0(puVar5,1);
  }
  return;
}

