// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402946

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_004811c0(float param_1,float param_2,float param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  int in_stack_00000038;
  int in_stack_0000003c;
  int in_stack_00000040;
  undefined4 in_stack_00000044;
  undefined4 auStack_a8 [26];
  undefined1 *puStack_40;
  undefined *puStack_3c;
  int iStack_38;
  undefined4 uStack_34;
  float *pfStack_30;
  float *pfStack_2c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  iVar1 = 0;
  piVar4 = &DAT_0058d5c0;
  do {
    if (*piVar4 == 0) {
      (&DAT_0058d5c0)[iVar1 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar1 * 0xe0) = iVar1;
      if (DAT_005ab27c < iVar1) {
        DAT_005ab27c = iVar1;
      }
      *(short *)(iVar1 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_004811f2;
    }
    piVar4 = piVar4 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar4 < 0x5a95c0);
  pfStack_2c = (float *)s_Internal_Error__cannot_create_pa_004ddf24;
  pfStack_30 = (float *)0x4811ec;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_004811f2:
  *(undefined4 *)(&DAT_0058d638 + iVar1 * 0xe0) = in_stack_00000044;
  if (in_stack_0000003c == 2) {
    iVar2 = 0xc;
  }
  else {
    iVar2 = (-(uint)(in_stack_0000003c != 1) & 0x10) + 0x10;
  }
  pfStack_2c = (float *)0x0;
  pfStack_30 = (float *)0x0;
  uStack_34 = 0;
  puStack_3c = &DAT_00403125;
  puStack_40 = &LAB_004019f1;
  puVar7 = auStack_a8;
  puVar6 = (undefined4 *)register0x00000010;
  iStack_38 = iVar2;
  for (iVar5 = 0x1a; puVar6 = puVar6 + 1, iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar7 = *puVar6;
    puVar7 = puVar7 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,iVar2,1);
  if (in_stack_00000040 != 0) {
    pfStack_2c = (float *)0x4812a9;
    uVar3 = thunk_FUN_00499e10();
    (&DAT_0058d640)[iVar1 * 0x38] = uVar3;
  }
  fStack_c = param_1 - _DAT_004c74f0;
  fStack_4 = param_3 - _DAT_004c74f0;
  fStack_8 = param_2;
  pfStack_2c = &fStack_18;
  *(undefined4 *)(&DAT_0058d680 + iVar1 * 0xe0) = 1;
  fStack_18 = param_1 + _DAT_004c74f0;
  uStack_34 = (&DAT_0058d610)[iVar1 * 0x38];
  pfStack_30 = &fStack_c;
  fStack_14 = param_2 + _DAT_004c74f0;
  fStack_10 = param_3 + _DAT_004c74f0;
  iStack_38 = 0x48133a;
  thunk_FUN_00496c30();
  if (in_stack_00000038 == 99) {
    (&DAT_0058d66c)[iVar1 * 0x38] = 1;
  }
  return iVar1;
}


