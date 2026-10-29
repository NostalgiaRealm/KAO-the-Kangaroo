// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004011c2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_004832b0(void)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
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
  undefined4 in_stack_00000038;
  undefined4 in_stack_0000003c;
  undefined4 in_stack_00000040;
  int in_stack_00000044;
  undefined4 auStack_a8 [25];
  undefined4 uStack_44;
  undefined1 *puStack_40;
  float *pfStack_3c;
  float *pfStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  char *pcStack_2c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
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
      goto LAB_004832e6;
    }
    piVar3 = piVar3 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar3 < 0x5a95c0);
  pcStack_2c = s_Internal_Error__cannot_create_pa_004ddf24;
  puStack_30 = (undefined1 *)0x4832e0;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_004832e6:
  pcStack_2c = (char *)0x0;
  puStack_30 = (undefined1 *)0x0;
  uStack_34 = 0;
  pfStack_38 = (float *)0x1;
  pfStack_3c = (float *)&DAT_00401375;
  puStack_40 = &LAB_00402397;
  iVar5 = iVar1 * 0xe0;
  puVar7 = auStack_a8;
  puVar6 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar6 = puVar6 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar7 = *puVar6;
    puVar7 = puVar7 + 1;
  }
  *(undefined4 *)(&DAT_0058d638 + iVar5) = 3;
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,1,1);
  pcStack_2c = (char *)0x48333c;
  thunk_FUN_004991f0();
  pcStack_2c = (char *)0x483347;
  uVar2 = __ftol();
  *(undefined4 *)(&DAT_0058d630 + iVar5) = uVar2;
  if (in_stack_00000044 != 0) {
    pcStack_2c = (char *)0x48335a;
    uVar2 = thunk_FUN_00499e10();
    (&DAT_0058d640)[iVar1 * 0x38] = uVar2;
  }
  in_stack_00000038 = *(undefined4 *)(&DAT_0058d608 + iVar5);
  puStack_30 = &stack0x00000004;
  pcStack_2c = (char *)0x0;
  uStack_34 = 0x11;
  in_stack_00000040 = 0;
  in_stack_00000044 = 5;
  in_stack_0000003c = 1;
  pfStack_38 = (float *)0x483390;
  uVar2 = FUN_00477a10();
  fStack_14 = in_stack_00000020 + _DAT_004c7b24;
  *(undefined4 *)(&DAT_0058d648 + iVar5) = uVar2;
  fStack_10 = in_stack_00000024 + _DAT_004c7b24;
  puStack_40 = (undefined1 *)(&DAT_0058d610)[iVar1 * 0x38];
  pfStack_38 = &fStack_18;
  pfStack_3c = &fStack_c;
  fStack_18 = in_stack_0000001c + _DAT_004c7b24;
  fStack_4 = in_stack_00000018 - _DAT_004c7b24;
  fStack_c = in_stack_00000010 - _DAT_004c7b24;
  fStack_8 = in_stack_00000014 - _DAT_004c7b24;
  uStack_44 = 0x483430;
  thunk_FUN_00496c30();
  return iVar1;
}


