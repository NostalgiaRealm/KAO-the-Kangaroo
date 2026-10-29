/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004029a0 thunk_FUN_00486720
 * Signature and identifiers may be inferred. Body: 004029a0-004029a4
 * Decompiler message: 
 */

int thunk_FUN_00486720(void)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 in_stack_00000038;
  undefined4 in_stack_0000003c;
  undefined4 in_stack_00000040;
  undefined4 in_stack_00000044;
  undefined4 auStack_a8 [24];
  undefined4 uStack_48;
  char *pcStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  char *pcStack_2c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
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
      goto LAB_00486756;
    }
    piVar3 = piVar3 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar3 < 0x5a95c0);
  pcStack_2c = s_Internal_Error__cannot_create_pa_004ddf24;
  puStack_30 = (undefined1 *)0x486750;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_00486756:
  pcStack_2c = (char *)0x0;
  puStack_30 = (undefined1 *)0x0;
  uStack_34 = 0;
  uStack_38 = 1;
  puStack_3c = &LAB_00402eaa;
  puStack_40 = &LAB_004031f7;
  iVar5 = iVar1 * 0xe0;
  puVar7 = auStack_a8;
  puVar6 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar6 = puVar6 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar7 = *puVar6;
    puVar7 = puVar7 + 1;
  }
  *(undefined4 *)(&DAT_0058d638 + iVar5) = 3;
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,1,1);
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  uStack_18 = 0x47800880;
  uStack_14 = 0x47800880;
  uStack_10 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar1 * 0x38],&uStack_c,&uStack_18);
  in_stack_00000038 = *(undefined4 *)(&DAT_0058d608 + iVar5);
  puStack_30 = &stack0x00000004;
  in_stack_00000040 = 0;
  pcStack_2c = (char *)0x0;
  uStack_34 = 0x11;
  in_stack_00000044 = 3;
  in_stack_0000003c = 2;
  uStack_38 = 0x486835;
  uVar2 = FUN_00477a10();
  puStack_3c = &stack0x00000010;
  *(undefined4 *)(&DAT_0058d648 + iVar5) = uVar2;
  pcStack_2c = (char *)0x0;
  puStack_30 = (undefined1 *)0x0;
  uStack_34 = 0x44000000;
  uStack_38 = 0x43000000;
  puStack_40 = (undefined1 *)0x1;
  pcStack_44 = s_engine_bomba_004de134;
  uStack_48 = 0x48685d;
  puStack_40 = (undefined1 *)thunk_FUN_0049e5c0();
  pcStack_44 = (char *)0x486866;
  uVar2 = thunk_FUN_0049e620();
  *(undefined4 *)(&DAT_0058d644 + iVar5) = uVar2;
  return iVar1;
}

