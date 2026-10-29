// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004031b6

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00485010(float *param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  float fVar6;
  float10 fVar7;
  float10 fVar8;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  fVar6 = (float)_DAT_004c77c0;
  param_1[0x12] = 0.0;
  param_1[0x13] = 0.0;
  if (param_1[5] != fVar6) {
    fVar7 = (float10)thunk_FUN_004991f0();
    param_1[3] = (float)(fVar7 * (float10)_DAT_004c7928);
    fVar8 = (float10)thunk_FUN_004991f0();
    fVar7 = (float10)_DAT_004c7258;
    param_1[5] = -1.0;
    param_1[4] = (float)(fVar8 * fVar7);
  }
  fStack_4 = 0.0;
  fVar6 = (float)((float10)*(uint *)(param_2 + 0x34) * (float10)_DAT_004c7020);
  fVar7 = (float10)fVar6 * (float10)_DAT_004c7b7c;
  fVar8 = (float10)fsin((float10)param_1[4] * (float10)_DAT_004c7a08);
  fStack_c = (float)(fVar7 * fVar8);
  fVar8 = (float10)fcos((float10)param_1[4] * (float10)_DAT_004c7a08);
  fStack_8 = (float)(fVar7 * fVar8 + (float10)_DAT_004c72a0);
  uVar1 = __ftol();
  thunk_FUN_00466840(&fStack_c,&fStack_c,uVar1);
  *param_1 = DAT_00578d24;
  param_1[1] = DAT_00578d28;
  param_1[2] = DAT_00578d2c;
  *param_1 = fStack_c + *param_1;
  param_1[1] = fStack_8 + param_1[1];
  param_1[2] = fStack_4 + param_1[2];
  param_1[0xf] = fVar6 * _DAT_004c7118;
  thunk_FUN_004991f0();
  iVar2 = __ftol();
  if (iVar2 == 0) {
    fVar6 = -NAN;
  }
  else if (iVar2 == 1) {
    thunk_FUN_004991f0();
    iVar2 = __ftol();
    fVar6 = (float)(iVar2 << 8 | 0xff800080);
  }
  else if (iVar2 == 2) {
    thunk_FUN_004991f0();
    uVar3 = __ftol();
    fVar6 = (float)(uVar3 | 0xff808000);
  }
  else {
    thunk_FUN_004991f0();
    thunk_FUN_004991f0();
    thunk_FUN_004991f0();
    uVar3 = __ftol();
    uVar4 = __ftol();
    uVar5 = __ftol();
    fVar6 = (float)(((uVar3 | 0xffffff00) << 8 | uVar4) << 8 | uVar5);
  }
  param_1[0x11] = fVar6;
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar6 = (float)thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_0058cc60);
    param_1[0x15] = fVar6;
    *(undefined4 *)((int)fVar6 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
  }
  return;
}


