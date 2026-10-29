// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402ed2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_0047d260(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 in_stack_00000010;
  float in_stack_00000014;
  undefined4 in_stack_00000018;
  undefined4 in_stack_0000001c;
  float in_stack_00000020;
  undefined4 in_stack_00000024;
  undefined4 auStack_a8 [26];
  undefined1 *puStack_40;
  code *pcStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  char *pcStack_2c;
  undefined4 uStack_18;
  float fStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  float fStack_8;
  undefined4 uStack_4;
  
  iVar2 = 0;
  piVar1 = &DAT_0058d5c0;
  do {
    if (*piVar1 == 0) {
      (&DAT_0058d5c0)[iVar2 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar2 * 0xe0) = iVar2;
      if (DAT_005ab27c < iVar2) {
        DAT_005ab27c = iVar2;
      }
      *(short *)(iVar2 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0047d294;
    }
    piVar1 = piVar1 + 0x38;
    iVar2 = iVar2 + 1;
  } while ((int)piVar1 < 0x5a95c0);
  pcStack_2c = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_30 = 0x47d28e;
  thunk_FUN_0042ec60();
  iVar2 = -1;
LAB_0047d294:
  pcStack_2c = (char *)0x0;
  uStack_30 = 0;
  uStack_34 = 0;
  uStack_38 = 10;
  pcStack_3c = thunk_FUN_0047cd00;
  puStack_40 = &LAB_00401212;
  puVar5 = auStack_a8;
  puVar4 = (undefined4 *)register0x00000010;
  for (iVar3 = 0x1a; puVar4 = puVar4 + 1, iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = *puVar4;
    puVar5 = puVar5 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar2 * 0x38,10,0);
  fStack_8 = in_stack_00000014 - (float)_DAT_004c72a0;
  uStack_c = in_stack_00000010;
  uStack_4 = in_stack_00000018;
  uStack_18 = in_stack_0000001c;
  fStack_14 = in_stack_00000020 + (float)_DAT_004c72f0;
  *(undefined4 *)(&DAT_0058d638 + iVar2 * 0xe0) = 10;
  uStack_10 = in_stack_00000024;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar2 * 0x38],&uStack_c,&uStack_18);
  return iVar2;
}


