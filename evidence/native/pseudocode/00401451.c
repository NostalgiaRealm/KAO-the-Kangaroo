// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401451

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_00451420(int param_1,int param_2,int param_3)

{
  undefined2 uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  float10 fVar5;
  float10 fVar6;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  if ((*(int *)(param_1 + 0x2c) == param_2) && (*(int *)(param_1 + 0x30) == param_3)) {
    return 0;
  }
  *(int *)(param_1 + 0x2c) = param_2;
  *(int *)(param_1 + 0x30) = param_3;
  thunk_FUN_0044ff50((float *)(param_1 + 0x10),*(undefined4 *)(param_1 + 0x4c),
                     *(undefined4 *)(param_1 + 0x50),param_2,param_3,*(undefined4 *)(param_1 + 0x3c)
                     ,*(undefined4 *)(param_1 + 0x38),*(undefined4 *)(param_1 + 0x44));
  if (*(int *)(param_1 + 0x40) != 3) {
    thunk_FUN_004502d0(param_1,*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0x58),
                       param_2,*(int *)(param_1 + 0x40),*(undefined4 *)(param_1 + 0x38),
                       *(undefined4 *)(param_1 + 0x44));
    goto LAB_00451546;
  }
  iVar2 = param_2 + 1;
  if (iVar2 == *(int *)(param_1 + 0x38)) {
    if (*(int *)(param_1 + 0x44) != 0) {
      iVar2 = 0;
      goto LAB_00451491;
    }
    iVar2 = param_2;
    iVar4 = 3;
LAB_00451499:
    if (iVar4 == param_3) goto LAB_00451546;
  }
  else {
LAB_00451491:
    iVar4 = param_1;
    if (iVar2 == param_2) goto LAB_00451499;
  }
  thunk_FUN_0044ff50(&fStack_c,*(undefined4 *)(param_1 + 0x4c),*(undefined4 *)(param_1 + 0x50),iVar2
                     ,param_3,*(undefined4 *)(param_1 + 0x3c),*(int *)(param_1 + 0x38),
                     *(undefined4 *)(param_1 + 0x44));
  fVar5 = (float10)fStack_c - (float10)*(float *)(param_1 + 0x10);
  fVar6 = (float10)fStack_8 - (float10)*(float *)(param_1 + 0x14);
  fStack_4 = fStack_4 - *(float *)(param_1 + 0x18);
  if ((float10)_DAT_004c73f0 < (float10)fStack_4 * (float10)fStack_4 + fVar6 * fVar6 + fVar5 * fVar5
     ) {
    fpatan((float10)fStack_4,fVar5);
    uVar1 = __ftol();
    *(undefined2 *)(param_1 + 0x48) = uVar1;
  }
LAB_00451546:
  thunk_FUN_004507d0(param_1 + 0x1c,*(undefined4 *)(param_1 + 0x5c),*(undefined4 *)(param_1 + 0x60),
                     param_2,*(undefined4 *)(param_1 + 0x38),*(undefined4 *)(param_1 + 0x44));
  uVar3 = thunk_FUN_00450630(*(undefined4 *)(param_1 + 100),*(undefined4 *)(param_1 + 0x68),param_2,
                             0xffffffff,0);
  *(undefined4 *)(param_1 + 0x20) = uVar3;
  fVar5 = (float10)thunk_FUN_004506c0(*(undefined4 *)(param_1 + 0x74),
                                      *(undefined4 *)(param_1 + 0x78),param_2,0x3f800000,
                                      *(undefined4 *)(param_1 + 0x38),
                                      *(undefined4 *)(param_1 + 0x44));
  *(float *)(param_1 + 0x24) = (float)fVar5;
  fVar5 = (float10)thunk_FUN_004506c0(*(undefined4 *)(param_1 + 0x6c),
                                      *(undefined4 *)(param_1 + 0x70),param_2,0x3f800000,
                                      *(undefined4 *)(param_1 + 0x38),
                                      *(undefined4 *)(param_1 + 0x44));
  *(float *)(param_1 + 0x28) = (float)fVar5;
  *(undefined4 *)(param_1 + 0x34) = 1;
  return 1;
}


