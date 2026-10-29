// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402c2f

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_0047ae20(void)

{
  int *piVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  float in_stack_00000010;
  float in_stack_00000014;
  float in_stack_00000018;
  float in_stack_0000001c;
  float in_stack_00000020;
  float in_stack_00000024;
  undefined4 auStack_b0 [26];
  undefined1 *puStack_48;
  code *pcStack_44;
  uint uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  char *pcStack_34;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  piVar1 = &DAT_0058d5c0;
  iVar4 = 0;
  do {
    if (*piVar1 == 0) {
      (&DAT_0058d5c0)[iVar4 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar4 * 0xe0) = iVar4;
      if (DAT_005ab27c < iVar4) {
        DAT_005ab27c = iVar4;
      }
      *(short *)(iVar4 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0047ae55;
    }
    piVar1 = piVar1 + 0x38;
    iVar4 = iVar4 + 1;
  } while ((int)piVar1 < 0x5a95c0);
  pcStack_34 = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_38 = 0x47ae4f;
  thunk_FUN_0042ec60();
  iVar4 = -1;
LAB_0047ae55:
  pcStack_34 = (char *)0x47ae7c;
  uVar2 = __ftol();
  *(undefined4 *)(&DAT_0058d638 + iVar4 * 0xe0) = uVar2;
  pcStack_34 = (char *)0x47aea9;
  uVar3 = __ftol();
  pcStack_34 = (char *)0x0;
  uStack_38 = 0;
  uStack_3c = 0;
  pcStack_44 = thunk_FUN_0047aac0;
  puStack_48 = &LAB_0040180c;
  puVar7 = auStack_b0;
  puVar6 = (undefined4 *)register0x00000010;
  uStack_40 = uVar3;
  for (iVar5 = 0x1a; puVar6 = puVar6 + 1, iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar7 = *puVar6;
    puVar7 = puVar7 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar4 * 0x38,uVar3,uVar3 >> 1);
  fStack_c = in_stack_00000010 - (float)_DAT_004c71b0;
  fStack_18 = in_stack_0000001c + (float)_DAT_004c71b0;
  fStack_14 = in_stack_00000020 + (float)_DAT_004c72a0;
  fStack_8 = in_stack_00000014 - (float)_DAT_004c72b0;
  fStack_4 = in_stack_00000018 - (float)_DAT_004c71b0;
  fStack_10 = in_stack_00000024 + (float)_DAT_004c71b0;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar4 * 0x38],&fStack_c,&fStack_18);
  return iVar4;
}


