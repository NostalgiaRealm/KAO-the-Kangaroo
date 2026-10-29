// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402504

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0041cf40(int param_1,int param_2)

{
  float *pfVar1;
  undefined4 uVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  undefined1 auStack_68 [104];
  
  pfVar1 = (float *)(param_1 + 8);
  *(undefined4 *)(param_1 + 0x118) = 0;
  fStack_80 = (*pfVar1 - DAT_00578d24) + *pfVar1;
  fStack_7c = (*(float *)(param_1 + 0xc) - DAT_00578d28) + *(float *)(param_1 + 0xc);
  fStack_78 = (*(float *)(param_1 + 0x10) - DAT_00578d2c) + *(float *)(param_1 + 0x10);
  thunk_FUN_004078f0(&fStack_80,pfVar1,*(undefined4 *)(param_1 + 0x24));
  fVar3 = (float10)FUN_004b314a();
  fVar4 = (float10)FUN_004b314a();
  fStack_84 = (float)fVar4;
  thunk_FUN_00477220(*(undefined4 *)(param_1 + 0x24c),auStack_68);
  fStack_88 = (_DAT_004cf1a4 + _DAT_004cf1a4) / (float)DAT_004cf1b8;
  if ((_DAT_004cf1a4 == _DAT_004c7084) && (*(int *)(param_1 + 600) == -1)) {
    *(undefined4 *)(param_1 + 600) = 0xf0;
  }
  if (fStack_88 == _DAT_004c7084) {
    fStack_84 = 0.0;
  }
  if ((0 < *(int *)(param_1 + 600)) &&
     (*(int *)(param_1 + 600) = *(int *)(param_1 + 600) + -1, param_2 == 0)) {
    *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + -1;
    *(int *)(param_1 + 0x40) = *(int *)(param_1 + 0x40) + -1;
  }
  if (*(int *)(param_1 + 600) == 1) {
    uVar2 = thunk_FUN_00492000(s_boss_elect1_004cf268);
    thunk_FUN_004916c0(uVar2);
    uVar2 = thunk_FUN_00492000(s_boss_elect2_004cf298);
    thunk_FUN_004916c0(uVar2);
    uVar2 = thunk_FUN_00492000(s_boss_elect3_004cf288);
    thunk_FUN_004916c0(uVar2);
    uVar2 = thunk_FUN_00492000(s_boss_elect4_004cf278);
    thunk_FUN_004916c0(uVar2);
    if ((DAT_004d2d48 == 1) || (DAT_004d2d48 == 2)) {
      uVar2 = 0x14;
    }
    else if (DAT_004d2d48 == 4) {
      uVar2 = 0x19;
    }
    else {
      uVar2 = 100;
    }
    *(undefined4 *)(param_1 + 0x118) = uVar2;
  }
  if (fStack_88 < fStack_84) {
    fStack_88 = (float)_DAT_004c7070 / fStack_84;
    fStack_84 = fStack_88 * fStack_84;
  }
  fVar3 = (float10)thunk_FUN_00407250(*(undefined4 *)(param_1 + 0x24),(float)fVar3);
  *(float *)(param_1 + 0x24) =
       (float)(fVar3 * (float10)fStack_84 + (float10)*(float *)(param_1 + 0x24));
  fVar3 = (float10)FUN_004b314a();
  fVar4 = (float10)fsin(fVar3 * (float10)_DAT_004c7160);
  fVar5 = (float10)fcos(fVar3 * (float10)_DAT_004c7160);
  fStack_74 = (float)(fVar4 * (float10)fStack_88) * _DAT_004c714c;
  fVar3 = (float10)_DAT_004c714c;
  *pfVar1 = fStack_74 + *pfVar1;
  *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_1 + 0xc);
  *(float *)(param_1 + 0x10) =
       (float)(fVar5 * (float10)fStack_88 * fVar3 + (float10)*(float *)(param_1 + 0x10));
  fVar3 = (float10)FUN_004b314a();
  *(float *)(param_1 + 0x24) = (float)fVar3;
  uVar2 = thunk_FUN_004071e0((float)fVar3);
  *(undefined4 *)(param_1 + 0x18) = uVar2;
  return;
}


