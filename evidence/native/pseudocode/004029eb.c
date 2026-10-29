// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004029eb

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_00479c10(void)

{
  float fVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  float in_stack_00000010;
  float in_stack_00000014;
  float in_stack_00000018;
  float in_stack_0000001c;
  float in_stack_00000020;
  float in_stack_00000024;
  undefined4 in_stack_00000038;
  int in_stack_0000004c;
  float in_stack_00000054;
  float in_stack_00000058;
  float in_stack_0000005c;
  float in_stack_00000060;
  float in_stack_00000064;
  float in_stack_00000068;
  undefined4 auStack_9c [26];
  undefined1 *puStack_34;
  code *pcStack_30;
  undefined4 *puStack_2c;
  undefined4 *puStack_28;
  undefined4 uStack_24;
  char *pcStack_20;
  float fStack_8;
  float fStack_4;
  
  iVar2 = 0;
  piVar4 = &DAT_0058d5c0;
  do {
    if (*piVar4 == 0) {
      (&DAT_0058d5c0)[iVar2 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar2 * 0xe0) = iVar2;
      if (DAT_005ab27c < iVar2) {
        DAT_005ab27c = iVar2;
      }
      *(short *)(iVar2 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_00479c46;
    }
    piVar4 = piVar4 + 0x38;
    iVar2 = iVar2 + 1;
  } while ((int)piVar4 < 0x5a95c0);
  pcStack_20 = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_24 = 0x479c40;
  thunk_FUN_0042ec60();
  iVar2 = -1;
LAB_00479c46:
  in_stack_00000058 = in_stack_00000014;
  in_stack_00000064 = in_stack_00000020;
  pcStack_20 = (char *)0x0;
  uStack_24 = 0;
  puStack_28 = (undefined4 *)in_stack_00000038;
  puStack_2c = (undefined4 *)0x0;
  pcStack_30 = thunk_FUN_004796a0;
  puStack_34 = &LAB_00401302;
  in_stack_00000054 = in_stack_00000010;
  in_stack_0000005c = in_stack_00000018;
  in_stack_00000060 = in_stack_0000001c;
  in_stack_00000068 = in_stack_00000024;
  puVar7 = auStack_9c;
  puVar6 = (undefined4 *)register0x00000010;
  for (iVar5 = 0x1a; puVar6 = puVar6 + 1, iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar7 = *puVar6;
    puVar7 = puVar7 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar2 * 0x38,in_stack_00000038,in_stack_00000038);
  if (in_stack_0000004c == 1) {
    fStack_8 = 32000.0;
    fStack_4 = 32000.0;
    fVar1 = _DAT_004c78b4;
  }
  else {
    fStack_8 = 256.0;
    fStack_4 = 256.0;
    fVar1 = _DAT_004c74f0;
  }
  in_stack_0000001c = fVar1 + in_stack_0000001c;
  pcStack_20 = (char *)0x0;
  puStack_28 = &stack0x0000001c;
  uStack_24 = 0;
  puStack_2c = &stack0x00000010;
  in_stack_00000020 = in_stack_00000020 + fStack_8;
  pcStack_30 = (code *)DAT_0058d0d0;
  in_stack_00000024 = in_stack_00000024 + fStack_4;
  in_stack_00000010 = in_stack_00000010 - fVar1;
  in_stack_00000014 = in_stack_00000014 - fStack_8;
  in_stack_00000018 = in_stack_00000018 - fStack_4;
  puStack_34 = (undefined1 *)0x479dab;
  uVar3 = thunk_FUN_0049e790();
  *(undefined4 *)(&DAT_0058d644 + iVar2 * 0xe0) = uVar3;
  (&DAT_0058d66c)[iVar2 * 0x38] = 1;
  (&DAT_0058d674)[iVar2 * 0x38] = 1;
  return iVar2;
}


