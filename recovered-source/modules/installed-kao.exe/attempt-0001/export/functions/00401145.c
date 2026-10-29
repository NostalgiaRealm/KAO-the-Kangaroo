/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401145 thunk_FUN_0047bb70
 * Signature and identifiers may be inferred. Body: 00401145-00401149
 * Decompiler message: 
 */

int thunk_FUN_0047bb70(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 in_stack_00000038;
  int in_stack_0000003c;
  undefined4 uVar6;
  undefined4 auStack_a8 [26];
  undefined1 *puStack_40;
  code *pcStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 *puStack_30;
  char *pcStack_2c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  iVar1 = 0;
  piVar2 = &DAT_0058d5c0;
  do {
    if (*piVar2 == 0) {
      (&DAT_0058d5c0)[iVar1 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar1 * 0xe0) = iVar1;
      if (DAT_005ab27c < iVar1) {
        DAT_005ab27c = iVar1;
      }
      *(short *)(iVar1 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0047bba2;
    }
    piVar2 = piVar2 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar2 < 0x5a95c0);
  pcStack_2c = s_Internal_Error__cannot_create_pa_004ddf24;
  puStack_30 = (undefined4 *)0x47bb9c;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_0047bba2:
  pcStack_2c = (char *)0x0;
  *(int *)(&DAT_0058d638 + iVar1 * 0xe0) = in_stack_0000003c;
  puStack_30 = (undefined4 *)0x0;
  uStack_34 = 0;
  uStack_38 = in_stack_00000038;
  pcStack_3c = thunk_FUN_0047b6b0;
  puStack_40 = &LAB_00402c20;
  if (in_stack_0000003c == 0) {
    puVar5 = auStack_a8;
    puVar4 = (undefined4 *)register0x00000010;
    for (iVar3 = 0x1a; puVar4 = puVar4 + 1, uVar6 = in_stack_00000038, iVar3 != 0;
        iVar3 = iVar3 + -1) {
      *puVar5 = *puVar4;
      puVar5 = puVar5 + 1;
    }
  }
  else {
    uVar6 = 1;
    puVar5 = auStack_a8;
    puVar4 = (undefined4 *)register0x00000010;
    for (iVar3 = 0x1a; puVar4 = puVar4 + 1, iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar5 = *puVar4;
      puVar5 = puVar5 + 1;
    }
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,in_stack_00000038,uVar6);
  if (in_stack_0000003c == 0) {
    pcStack_2c = &stack0x0000001c;
    puStack_30 = (undefined4 *)&stack0x00000010;
  }
  else {
    pcStack_2c = (char *)&uStack_18;
    uStack_c = 0xc7800880;
    uStack_8 = 0xc7800880;
    uStack_4 = 0xc7800880;
    uStack_18 = 0x47800880;
    uStack_14 = 0x47800880;
    uStack_10 = 0x47800880;
    puStack_30 = &uStack_c;
  }
  uStack_34 = (&DAT_0058d610)[iVar1 * 0x38];
  uStack_38 = 0x47bcb3;
  thunk_FUN_00496c30();
  return iVar1;
}

