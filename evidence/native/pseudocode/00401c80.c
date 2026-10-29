// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401c80

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0048c070(float *param_1,undefined4 *param_2)

{
  float *pfVar1;
  float10 fVar2;
  int iVar3;
  undefined1 uVar4;
  float fVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  int iVar8;
  undefined4 uVar9;
  float10 fVar10;
  float10 fVar11;
  float10 fVar12;
  float10 fVar13;
  int iStack_674;
  float fStack_670;
  float fStack_66c;
  float fStack_668;
  undefined4 uStack_664;
  undefined4 auStack_660 [408];
  
  pfVar1 = (float *)(param_2 + 9);
  *pfVar1 = 1.0;
  param_2[10] = 0x3f800000;
  param_2[0xb] = 0x3f800000;
  fVar5 = SQRT((float)param_2[0xb] * (float)param_2[0xb] +
               (float)param_2[10] * (float)param_2[10] + *pfVar1 * *pfVar1);
  if (_DAT_004c7084 < fVar5) {
    fVar5 = _DAT_004c707c / fVar5;
    *pfVar1 = fVar5 * *pfVar1;
    param_2[10] = fVar5 * (float)param_2[10];
    param_2[0xb] = fVar5 * (float)param_2[0xb];
  }
  thunk_FUN_00466840(pfVar1,pfVar1,CONCAT22(0x3f80,DAT_00578d1c._2_2_));
  *param_1 = 0.0;
  param_1[1] = 0.0;
  param_1[2] = 0.0;
  fStack_670 = *pfVar1 * _DAT_004c7274;
  fStack_66c = (float)param_2[10] * _DAT_004c7274;
  fStack_668 = (float)param_2[0xb] * _DAT_004c7274;
  *param_1 = *param_1 - fStack_670;
  param_1[1] = param_1[1] - fStack_66c;
  param_1[2] = param_1[2] - fStack_668;
  thunk_FUN_00466840(&fStack_670,pfVar1,0x3fff);
  fVar10 = (float10)thunk_FUN_004991f0();
  fVar11 = (float10)_DAT_004c71f0;
  param_1[1] = 6.0;
  fVar11 = ((float10)_DAT_004c74f4 - fVar10 * fVar11) * (float10)_DAT_004c74f8;
  fStack_670 = (float)((float10)fStack_670 * fVar11);
  fStack_66c = (float)((float10)fStack_66c * fVar11);
  fStack_668 = (float)((float10)fStack_668 * fVar11);
  *param_1 = fStack_670 + *param_1;
  param_1[2] = fStack_668 + param_1[2];
  fVar12 = (float10)thunk_FUN_004991f0();
  fVar11 = (float10)_DAT_004c7ca8;
  fVar13 = (float10)thunk_FUN_004991f0();
  fVar10 = (float10)_DAT_004c7ca8;
  param_1[4] = 0.0;
  fVar2 = (float10)_DAT_004c77b0;
  param_1[3] = (float)_DAT_004c77b0 - (float)(fVar12 * fVar11);
  param_1[5] = (float)(fVar2 - fVar13 * fVar10);
  param_1[3] = param_1[3] + *pfVar1;
  param_1[4] = param_1[4] + (float)param_2[10];
  param_1[5] = param_1[5] + (float)param_2[0xb];
  if (param_1[4] < (float)_DAT_004c7470) {
    param_1[4] = 0.1;
  }
  param_1[3] = param_1[3] * _DAT_004c7a84;
  param_1[4] = param_1[4] * _DAT_004c7a84;
  param_1[5] = param_1[5] * _DAT_004c7a84;
  param_1[6] = 0.0;
  param_1[7] = 0.0;
  param_1[8] = 0.0;
  param_1[0x12] = 0.0;
  thunk_FUN_004991f0();
  fVar5 = (float)__ftol();
  param_1[0x13] = fVar5;
  if (DAT_0055ae4c == 0) {
    param_1[0x11] = 2.3509886e-38;
  }
  else {
    param_1[0x11] = 2.118319e-38;
  }
  if (DAT_005ab2a0 == 0) {
    param_1[0xf] = 8.0;
  }
  else {
    param_1[0xf] = 0.0;
  }
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar5 = (float)thunk_FUN_00496250(param_2[0x13],DAT_004dc868);
    param_1[0x15] = fVar5;
    *(undefined4 *)((int)fVar5 + 0x34) = 0x80ffffff;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 2;
  }
  if (param_1[0x15] == -NAN) {
    fVar5 = (float)thunk_FUN_00496740(param_2[0x13],DAT_0058cc80,100,0x66);
    param_1[0x15] = fVar5;
    *(undefined1 *)((int)fVar5 + 0x20) = 2;
    *(byte *)((int)param_1[0x15] + 0x21) = *(byte *)((int)param_1[0x15] + 0x21) & 0xfe;
    iVar8 = 0x32;
    puVar6 = auStack_660 + 3;
    do {
      iVar8 = iVar8 + -1;
      puVar6[-3] = *param_2;
      uVar9 = param_2[1];
      puVar6[-2] = uVar9;
      puVar6[-1] = param_2[2];
      *puVar6 = 0;
      puVar6 = puVar6 + 4;
    } while (iVar8 != 0);
    thunk_FUN_00496940(param_1[0x15],auStack_660);
    iStack_674 = 0;
    iVar8 = 0;
    do {
      uVar4 = __ftol();
      uVar9 = CONCAT31((int3)((uint)uVar9 >> 8),uVar4);
      iVar3 = iStack_674 * 2;
      uVar7 = __ftol();
      uStack_664 = CONCAT31(uStack_664._1_3_,(char)uVar7);
      thunk_FUN_004968c0(param_1[0x15],iVar8,iVar3,uVar9,0xff,iStack_674 * 2 + 2,uVar7,0xff,
                         iVar3 + 1,uVar9,0,1);
      thunk_FUN_004968c0(param_1[0x15],iVar8 + 1,iStack_674 * 2 + 2,uStack_664,0xff,iVar3 + 3,
                         uStack_664,0,iVar3 + 1,uVar9,0,1);
      iVar8 = iVar8 + 2;
      iStack_674 = iStack_674 + 1;
    } while (iVar8 < 100);
  }
  return;
}


