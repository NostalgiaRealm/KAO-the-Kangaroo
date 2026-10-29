// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040178f

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_0047ea50(void)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  float in_stack_00000010;
  undefined4 in_stack_00000014;
  float in_stack_00000018;
  float in_stack_0000001c;
  undefined4 in_stack_00000020;
  float in_stack_00000024;
  int in_stack_0000003c;
  undefined4 auStack_a8 [26];
  undefined1 *puStack_40;
  code *pcStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  float *pfStack_30;
  float *pfStack_2c;
  float fStack_18;
  undefined4 uStack_14;
  float fStack_10;
  float fStack_c;
  undefined4 uStack_8;
  float fStack_4;
  
  iVar1 = 0;
  piVar3 = &DAT_0058d5c0;
  do {
    if (*piVar3 == 0) {
      (&DAT_0058d5c0)[iVar1 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar1 * 0xe0) = iVar1;
      if (DAT_005ab27c < iVar1) {
        DAT_005ab27c = iVar1;
      }
      *(short *)(iVar1 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0047ea86;
    }
    piVar3 = piVar3 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar3 < 0x5a95c0);
  pfStack_2c = (float *)s_Internal_Error__cannot_create_pa_004ddf24;
  pfStack_30 = (float *)0x47ea80;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_0047ea86:
  pfStack_2c = (float *)0x0;
  pfStack_30 = (float *)0x1;
  uStack_34 = 0;
  uStack_38 = 0;
  pcStack_3c = thunk_FUN_0047e670;
  puStack_40 = &LAB_0040127b;
  puVar6 = auStack_a8;
  puVar5 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar5 = puVar5 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *puVar5;
    puVar6 = puVar6 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,1,1);
  if (in_stack_0000003c != 0) {
    pfStack_2c = (float *)0x47eadd;
    uVar2 = thunk_FUN_00499e10();
    (&DAT_0058d640)[iVar1 * 0x38] = uVar2;
  }
  fStack_c = in_stack_00000010 - (float)_DAT_004c72a0;
  fStack_4 = in_stack_00000018 - (float)_DAT_004c72a0;
  uStack_8 = in_stack_00000014;
  uStack_34 = (&DAT_0058d610)[iVar1 * 0x38];
  fStack_18 = in_stack_0000001c + (float)_DAT_004c72a0;
  uStack_14 = in_stack_00000020;
  pfStack_2c = &fStack_18;
  pfStack_30 = &fStack_c;
  fStack_10 = in_stack_00000024 + (float)_DAT_004c72a0;
  uStack_38 = 0x47eb61;
  thunk_FUN_00496c30();
  return iVar1;
}


