/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040181b thunk_FUN_00484330
 * Signature and identifiers may be inferred. Body: 0040181b-0040181f
 * Decompiler message: 
 */

int thunk_FUN_00484330(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 in_stack_00000038;
  undefined4 auStack_9c [25];
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  char *pcStack_20;
  undefined4 uStack_c;
  undefined4 uStack_8;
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
      goto LAB_00484364;
    }
    piVar1 = piVar1 + 0x38;
    iVar2 = iVar2 + 1;
  } while ((int)piVar1 < 0x5a95c0);
  pcStack_20 = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_24 = 0x48435e;
  thunk_FUN_0042ec60();
  iVar2 = -1;
LAB_00484364:
  pcStack_20 = (char *)0x0;
  uStack_24 = in_stack_00000038;
  uStack_28 = 0;
  uStack_2c = 0;
  puStack_30 = &LAB_00402991;
  puStack_34 = &LAB_00401e38;
  puVar5 = auStack_9c;
  puVar4 = (undefined4 *)register0x00000010;
  for (iVar3 = 0x1a; puVar4 = puVar4 + 1, iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = *puVar4;
    puVar5 = puVar5 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar2 * 0x38,in_stack_00000038,in_stack_00000038);
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  param_1 = 0x47800880;
  param_2 = 0x47800880;
  param_3 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar2 * 0x38],&uStack_c,&param_1);
  pcStack_20 = (char *)0x0;
  uStack_24 = 0;
  uStack_28 = 0;
  uStack_2c = 0;
  puStack_30 = (undefined1 *)0x0;
  puStack_34 = (undefined1 *)DAT_0058d130;
  uStack_38 = 0x484420;
  thunk_FUN_0049e620();
  return iVar2;
}

