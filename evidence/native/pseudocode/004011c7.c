// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004011c7

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_0047fb00(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  float in_stack_00000010;
  float in_stack_00000014;
  float in_stack_00000018;
  uint in_stack_00000038;
  int in_stack_00000040;
  undefined4 auStack_a8 [22];
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  code *pcStack_3c;
  uint uStack_38;
  undefined4 uStack_34;
  float *pfStack_30;
  float *pfStack_2c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  iVar3 = 0;
  piVar1 = &DAT_0058d5c0;
  do {
    if (*piVar1 == 0) {
      (&DAT_0058d5c0)[iVar3 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar3 * 0xe0) = iVar3;
      if (DAT_005ab27c < iVar3) {
        DAT_005ab27c = iVar3;
      }
      *(short *)(iVar3 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0047fb34;
    }
    piVar1 = piVar1 + 0x38;
    iVar3 = iVar3 + 1;
  } while ((int)piVar1 < 0x5a95c0);
  pfStack_2c = (float *)s_Internal_Error__cannot_create_pa_004ddf24;
  pfStack_30 = (float *)0x47fb2e;
  thunk_FUN_0042ec60();
  iVar3 = -1;
LAB_0047fb34:
  *(undefined4 *)(&DAT_0058d638 + iVar3 * 0xe0) = 5;
  if (0x40 < in_stack_00000038) {
    in_stack_00000038 = 0x40;
  }
  pfStack_2c = (float *)0x0;
  pfStack_30 = (float *)0x0;
  uStack_34 = 0;
  pcStack_3c = thunk_FUN_0047f660;
  puStack_40 = &LAB_004012d0;
  puVar6 = auStack_a8;
  puVar5 = (undefined4 *)register0x00000010;
  uStack_38 = in_stack_00000038;
  for (iVar4 = 0x1a; puVar5 = puVar5 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *puVar5;
    puVar6 = puVar6 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,in_stack_00000038,in_stack_00000038 >> 1);
  if (in_stack_00000040 != 0) {
    pfStack_2c = (float *)0x47fba8;
    uVar2 = thunk_FUN_00499e10();
    (&DAT_0058d640)[iVar3 * 0x38] = uVar2;
  }
  fStack_c = in_stack_00000010 - _DAT_004c74ec;
  fStack_4 = in_stack_00000018 - _DAT_004c74ec;
  uStack_34 = (&DAT_0058d610)[iVar3 * 0x38];
  fStack_8 = in_stack_00000014;
  pfStack_2c = &fStack_18;
  pfStack_30 = &fStack_c;
  fStack_18 = in_stack_00000010 + _DAT_004c74ec;
  fStack_14 = in_stack_00000014 + _DAT_004c74f0;
  fStack_10 = in_stack_00000018 + _DAT_004c74ec;
  uStack_38 = 0x47fc2e;
  thunk_FUN_00496c30();
  uStack_38 = 0;
  pcStack_3c = (code *)0x0;
  puStack_40 = (undefined1 *)0x44200000;
  puStack_48 = &stack0x00000010;
  uStack_44 = 0x43000000;
  uStack_4c = DAT_0058d108;
  uStack_50 = 0x47fc4d;
  uVar2 = thunk_FUN_0049e620();
  *(undefined4 *)(&DAT_0058d644 + iVar3 * 0xe0) = uVar2;
  return iVar3;
}


