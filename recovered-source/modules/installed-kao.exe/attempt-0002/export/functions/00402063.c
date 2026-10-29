/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402063 thunk_FUN_00486b20
 * Signature and identifiers may be inferred. Body: 00402063-00402067
 * Decompiler message: 
 */

int thunk_FUN_00486b20(void)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 uStack00000004;
  undefined4 uStack00000008;
  undefined4 uStack0000000c;
  undefined4 in_stack_00000010;
  undefined4 in_stack_00000014;
  undefined4 in_stack_00000018;
  undefined4 auStack_90 [26];
  code *pcStack_28;
  code *pcStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  char *pcStack_14;
  
  uStack00000004 = in_stack_00000010;
  uStack00000008 = in_stack_00000014;
  uStack0000000c = in_stack_00000018;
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
      goto LAB_00486b6b;
    }
    piVar3 = piVar3 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar3 < 0x5a95c0);
  pcStack_14 = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_18 = 0x486b65;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_00486b6b:
  pcStack_14 = (char *)0x0;
  uStack_18 = 0;
  uStack_1c = 0;
  uStack_20 = 0;
  pcStack_24 = reviewed_ilt_target_00486930;
  pcStack_28 = thunk_FUN_00486950;
  puVar5 = auStack_90;
  for (iVar4 = 0x1a; register0x00000010 = (BADSPACEBASE *)((int)register0x00000010 + 4), iVar4 != 0;
      iVar4 = iVar4 + -1) {
    *puVar5 = *(undefined4 *)register0x00000010;
    puVar5 = puVar5 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,0,0);
  uVar2 = thunk_FUN_00499e10();
  (&DAT_0058d640)[iVar1 * 0x38] = uVar2;
  (&DAT_0058d66c)[iVar1 * 0x38] = 1;
  thunk_FUN_00499f60((&DAT_0058d640)[iVar1 * 0x38],0);
  return iVar1;
}

