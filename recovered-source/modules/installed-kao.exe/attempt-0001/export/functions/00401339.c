/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401339 thunk_FUN_0047c020
 * Signature and identifiers may be inferred. Body: 00401339-0040133d
 * Decompiler message: 
 */

int thunk_FUN_0047c020(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int in_stack_00000038;
  int in_stack_0000003c;
  undefined4 in_stack_00000040;
  undefined4 auStack_9c [26];
  undefined1 *puStack_34;
  code *pcStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  char *pcStack_20;
  int aiStack_c [3];
  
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
      goto LAB_0047c056;
    }
    piVar3 = piVar3 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar3 < 0x5a95c0);
  pcStack_20 = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_24 = 0x47c050;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_0047c056:
  pcStack_20 = (char *)0x0;
  uStack_24 = 0;
  uStack_28 = 0;
  uStack_2c = 1;
  pcStack_30 = thunk_FUN_0047bd20;
  puStack_34 = &LAB_00401b95;
  puVar6 = auStack_9c;
  puVar5 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar5 = puVar5 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *puVar5;
    puVar6 = puVar6 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,1,1);
  aiStack_c[0] = in_stack_0000003c - in_stack_00000038;
  aiStack_c[1] = 0;
  param_1 = in_stack_00000040;
  param_2 = 0;
  uVar2 = __ftol();
  *(undefined4 *)(&DAT_0058d62c + iVar1 * 0xe0) = uVar2;
  aiStack_c[0] = -0x387ff780;
  aiStack_c[1] = 0xc7800880;
  aiStack_c[2] = 0xc7800880;
  param_1 = 0x47800880;
  param_2 = 0x47800880;
  param_3 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar1 * 0x38],aiStack_c,&param_1);
  return iVar1;
}

