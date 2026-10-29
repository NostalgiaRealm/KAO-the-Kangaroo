// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402bee

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_0047f400(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  float in_stack_00000010;
  float in_stack_00000014;
  float in_stack_00000018;
  undefined4 auStack_a8 [25];
  undefined4 uStack_44;
  undefined1 *puStack_40;
  code *pcStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  char *pcStack_2c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  piVar1 = &DAT_0058d5c0;
  iVar5 = 0;
  do {
    if (*piVar1 == 0) {
      (&DAT_0058d5c0)[iVar5 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar5 * 0xe0) = iVar5;
      if (DAT_005ab27c < iVar5) {
        DAT_005ab27c = iVar5;
      }
      *(short *)(iVar5 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0047f434;
    }
    piVar1 = piVar1 + 0x38;
    iVar5 = iVar5 + 1;
  } while ((int)piVar1 < 0x5a95c0);
  pcStack_2c = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_30 = 0x47f42e;
  thunk_FUN_0042ec60();
  iVar5 = -1;
LAB_0047f434:
  pcStack_2c = (char *)0x0;
  uStack_30 = 8;
  uStack_34 = 0;
  uStack_38 = 0;
  pcStack_3c = thunk_FUN_0047ef60;
  puStack_40 = &LAB_00401cb2;
  iVar4 = iVar5 * 0xe0;
  puVar7 = auStack_a8;
  puVar6 = (undefined4 *)register0x00000010;
  for (iVar3 = 0x1a; puVar6 = puVar6 + 1, iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar7 = *puVar6;
    puVar7 = puVar7 + 1;
  }
  *(undefined4 *)(&DAT_0058d638 + iVar4) = 0x32;
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar5 * 0x38,8,8);
  uVar2 = thunk_FUN_00499e10();
  fStack_18 = in_stack_00000010 + _DAT_004c74ec;
  (&DAT_0058d640)[iVar5 * 0x38] = uVar2;
  fStack_14 = in_stack_00000014 + _DAT_004c74ec;
  *(undefined4 *)(iVar4 + 0x58d5fc) = 0;
  fStack_10 = in_stack_00000018 + _DAT_004c74ec;
  fStack_c = in_stack_00000010 - _DAT_004c74ec;
  fStack_8 = in_stack_00000014 - _DAT_004c74ec;
  fStack_4 = in_stack_00000018 - _DAT_004c74ec;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar5 * 0x38],&fStack_c,&fStack_18);
  pcStack_3c = (code *)&stack0x00000010;
  pcStack_2c = (char *)0x0;
  uStack_30 = 0;
  uStack_34 = 0x44800000;
  uStack_38 = 0x43000000;
  puStack_40 = (undefined1 *)DAT_0058d104;
  uStack_44 = 0x47f58b;
  uVar2 = thunk_FUN_0049e620();
  *(undefined4 *)(&DAT_0058d644 + iVar4) = uVar2;
  return iVar5;
}


