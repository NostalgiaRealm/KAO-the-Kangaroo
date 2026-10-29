// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401ae1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00489800(float *param_1,undefined4 *param_2)

{
  float *pfVar1;
  float10 fVar2;
  float10 fVar3;
  int iVar4;
  undefined1 uVar5;
  float fVar6;
  uint uVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  int iVar10;
  float10 fVar11;
  float10 fVar12;
  float10 fVar13;
  float10 fVar14;
  float10 fVar15;
  int iStack_678;
  float fStack_670;
  float fStack_66c;
  float fStack_668;
  undefined4 uStack_664;
  undefined4 auStack_660 [408];
  
  pfVar1 = (float *)(param_2 + 9);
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
  fVar11 = (float10)thunk_FUN_004991f0();
  fVar12 = (float10)_DAT_004c71f0;
  param_1[1] = 6.0;
  fVar12 = ((float10)_DAT_004c74f4 - fVar11 * fVar12) * (float10)_DAT_004c74f8;
  fStack_670 = (float)((float10)fStack_670 * fVar12);
  fStack_66c = (float)((float10)fStack_66c * fVar12);
  fStack_668 = (float)((float10)fStack_668 * fVar12);
  *param_1 = fStack_670 + *param_1;
  param_1[2] = fStack_668 + param_1[2];
  fVar13 = (float10)thunk_FUN_004991f0();
  fVar12 = (float10)_DAT_004c7cb8;
  fVar14 = (float10)thunk_FUN_004991f0();
  fVar11 = (float10)_DAT_004c7ca8;
  fVar15 = (float10)thunk_FUN_004991f0();
  fVar2 = (float10)_DAT_004c7ca8;
  fVar3 = (float10)_DAT_004c77b0;
  param_1[3] = (float)_DAT_004c77b0 - (float)(fVar14 * fVar11);
  param_1[4] = (float)(fVar13 * fVar12) + (float)_DAT_004c77e8;
  param_1[5] = (float)(fVar3 - fVar15 * fVar2);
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
  fVar6 = (float)__ftol();
  param_1[0x13] = fVar6;
  thunk_FUN_004991f0();
  uVar7 = __ftol();
  param_1[0x11] = (float)((uVar7 << 8 | uVar7) << 8 | uVar7);
  if (DAT_005ab2a0 == 0) {
    param_1[0xf] = 8.0;
  }
  else {
    param_1[0xf] = 0.0;
  }
  if ((float)param_2[0xc] == _DAT_004c7084) {
    fVar6 = (float)_DAT_004c7350;
    param_1[0x11] = (float)&DAT_00603000;
    param_1[0xf] = param_1[0xf] * fVar6;
  }
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar6 = (float)thunk_FUN_00496250(param_2[0x13],DAT_004dc868);
    param_1[0x15] = fVar6;
    *(undefined4 *)((int)fVar6 + 0x34) = 0x80ffffff;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 2;
  }
  if (param_1[0x15] == -NAN) {
    fVar6 = (float)thunk_FUN_00496740(param_2[0x13],DAT_0058cc80,100,0x66);
    param_1[0x15] = fVar6;
    *(undefined1 *)((int)fVar6 + 0x20) = 2;
    *(byte *)((int)param_1[0x15] + 0x21) = *(byte *)((int)param_1[0x15] + 0x21) & 0xfe;
    iVar10 = 0x32;
    puVar8 = auStack_660 + 3;
    do {
      iVar10 = iVar10 + -1;
      puVar8[-3] = *param_2;
      puVar8[-2] = param_2[1];
      puVar8[-1] = param_2[2];
      *puVar8 = 0;
      puVar8 = puVar8 + 4;
    } while (iVar10 != 0);
    thunk_FUN_00496940(param_1[0x15],auStack_660);
    iStack_678 = 0;
    iVar10 = 0;
    do {
      uVar5 = __ftol();
      iVar4 = iStack_678 * 2;
      uVar9 = __ftol();
      uStack_664 = CONCAT31(uStack_664._1_3_,(char)uVar9);
      thunk_FUN_004968c0(param_1[0x15],iVar10,iVar4,uVar5,0xff,iStack_678 * 2 + 2,uVar9,0xff,
                         iVar4 + 1,uVar5,0,1);
      thunk_FUN_004968c0(param_1[0x15],iVar10 + 1,iStack_678 * 2 + 2,uStack_664,0xff,iVar4 + 3,
                         uStack_664,0,iVar4 + 1,uVar5,0,1);
      iVar10 = iVar10 + 2;
      iStack_678 = iStack_678 + 1;
    } while (iVar10 < 100);
  }
  return;
}


