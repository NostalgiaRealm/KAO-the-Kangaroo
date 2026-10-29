/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f22 thunk_FUN_0048eb10
 * Signature and identifiers may be inferred. Body: 00402f22-00402f26
 * Decompiler message: 
 */

int thunk_FUN_0048eb10(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int in_stack_0000003c;
  undefined4 auStack_a8 [24];
  undefined4 uStack_48;
  char *pcStack_44;
  undefined1 *puStack_40;
  code *pcStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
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
      goto LAB_0048eb46;
    }
    piVar2 = piVar2 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar2 < 0x5a95c0);
  pcStack_2c = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_30 = 0x48eb40;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_0048eb46:
  pcStack_2c = (char *)0x0;
  uStack_30 = 0;
  uStack_34 = 0;
  uStack_38 = 8;
  pcStack_3c = thunk_FUN_0048e7d0;
  puStack_40 = &LAB_00402d47;
  puVar5 = auStack_a8;
  puVar4 = (undefined4 *)register0x00000010;
  for (iVar3 = 0x1a; puVar4 = puVar4 + 1, iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = *puVar4;
    puVar5 = puVar5 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,8,8);
  *(undefined4 *)(&DAT_0058d62c + iVar1 * 0xe0) = 0x80;
  DAT_005aaf88 = 1;
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  uStack_18 = 0x47800880;
  uStack_14 = 0x47800880;
  uStack_10 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar1 * 0x38],&uStack_c,&uStack_18);
  if (in_stack_0000003c == 0x44c) {
    pcStack_2c = (char *)0x0;
    uStack_30 = 0;
    uStack_34 = 0;
    uStack_38 = 0;
    pcStack_3c = (code *)0x0;
    puStack_40 = (undefined1 *)0x1;
    pcStack_44 = s_engine_cwirki_004de204;
    uStack_48 = 0x48ec2e;
    puStack_40 = (undefined1 *)thunk_FUN_0049e5c0();
    pcStack_44 = (char *)0x48ec37;
    thunk_FUN_0049e620();
  }
  return iVar1;
}

