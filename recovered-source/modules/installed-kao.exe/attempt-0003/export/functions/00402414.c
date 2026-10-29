/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402414 thunk_FUN_0047a180
 * Signature and identifiers may be inferred. Body: 00402414-00402418
 * Decompiler message: 
 */

int thunk_FUN_0047a180(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 in_stack_00000034;
  undefined4 *in_stack_0000006c;
  undefined4 auStack_a0 [26];
  code *pcStack_38;
  code *pcStack_34;
  undefined4 uStack_30;
  int iStack_2c;
  undefined4 *puStack_28;
  char *pcStack_24;
  int iStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  iStack_10 = 0;
  piVar2 = &DAT_0058d5c0;
  do {
    if (*piVar2 == 0) {
      (&DAT_0058d5c0)[iStack_10 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iStack_10 * 0xe0) = iStack_10;
      if (DAT_005ab27c < iStack_10) {
        DAT_005ab27c = iStack_10;
      }
      *(short *)(iStack_10 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0047a1bf;
    }
    piVar2 = piVar2 + 0x38;
    iStack_10 = iStack_10 + 1;
  } while ((int)piVar2 < 0x5a95c0);
  pcStack_24 = s_Internal_Error__cannot_create_pa_004ddf24;
  puStack_28 = (undefined4 *)0x47a1b0;
  thunk_FUN_0042ec60();
  iStack_10 = -1;
LAB_0047a1bf:
  in_stack_00000034 = *in_stack_0000006c;
  pcStack_24 = (char *)0x47a1d1;
  thunk_FUN_004991f0();
  pcStack_24 = "j";
  iVar1 = __ftol();
  pcStack_24 = (char *)0x0;
  iStack_2c = iVar1 + -1;
  puStack_28 = (undefined4 *)0x0;
  uStack_30 = 1;
  pcStack_34 = reviewed_ilt_target_00479e40;
  pcStack_38 = thunk_FUN_00479f70;
  iVar4 = iStack_10 * 0xe0;
  piVar2 = &DAT_0058d5a8 + iStack_10 * 0x38;
  puVar6 = auStack_a0;
  puVar5 = (undefined4 *)register0x00000010;
  for (iVar3 = 0x1a; puVar5 = puVar5 + 1, iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = *puVar5;
    puVar6 = puVar6 + 1;
  }
  thunk_FUN_004794d0(piVar2,iVar1,0);
  *(undefined4 *)(&DAT_0058d62c + iVar4) = 0xf;
  iVar1 = 0;
  *(undefined4 *)(*(int *)(iVar4 + 0x58d5bc) + 0x54) = 0xfffffffe;
  *(int *)(iVar4 + 0x58d5b0) = *(int *)(iVar4 + 0x58d5ac);
  if (0 < *(int *)(iVar4 + 0x58d5ac)) {
    iVar3 = 0;
    do {
      pcStack_24 = &DAT_0058d5c4 + iVar4;
      puStack_28 = (undefined4 *)(*(int *)(iVar4 + 0x58d5bc) + iVar3);
      iStack_2c = 0x47a26b;
      (*(code *)(&DAT_0058d5b4)[iStack_10 * 0x38])();
      iVar1 = iVar1 + 1;
      *piVar2 = *piVar2 + 1;
      iVar3 = iVar3 + 0x60;
    } while (iVar1 < *(int *)(iVar4 + 0x58d5b0));
  }
  iStack_2c = (&DAT_0058d610)[iStack_10 * 0x38];
  pcStack_24 = (char *)&param_1;
  puStack_28 = &uStack_c;
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  param_1 = 0x47800880;
  param_2 = 0x47800880;
  param_3 = 0x47800880;
  uStack_30 = 0x47a2c9;
  thunk_FUN_00496c30();
  return iStack_10;
}

