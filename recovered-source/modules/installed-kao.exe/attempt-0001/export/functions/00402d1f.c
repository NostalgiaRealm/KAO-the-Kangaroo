/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d1f thunk_FUN_004903a0
 * Signature and identifiers may be inferred. Body: 00402d1f-00402d23
 * Decompiler message: 
 */

int thunk_FUN_004903a0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 in_stack_00000040;
  undefined4 auStack_9c [24];
  undefined4 uStack_3c;
  char *pcStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  char *pcStack_20;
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
      goto LAB_004903d6;
    }
    piVar3 = piVar3 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar3 < 0x5a95c0);
  pcStack_20 = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_24 = 0x4903d0;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_004903d6:
  pcStack_20 = (char *)0x0;
  uStack_24 = 0;
  uStack_28 = 0;
  uStack_2c = 0x80;
  puStack_30 = &LAB_00401ca8;
  puStack_34 = &LAB_00402018;
  in_stack_00000040 = 0x200;
  puVar6 = auStack_9c;
  puVar5 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar5 = puVar5 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *puVar5;
    puVar6 = puVar6 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,0x80,1);
  uVar2 = thunk_FUN_00499e10();
  (&DAT_0058d640)[iVar1 * 0x38] = uVar2;
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  param_1 = 0x47800880;
  param_2 = 0x47800880;
  param_3 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar1 * 0x38],&uStack_c,&param_1);
  *(undefined4 *)(&DAT_0058d638 + iVar1 * 0xe0) = 1;
  pcStack_20 = (char *)0x0;
  uStack_24 = 0;
  uStack_28 = 0;
  uStack_2c = 0;
  puStack_30 = (undefined1 *)0x0;
  puStack_34 = (undefined1 *)0x0;
  pcStack_38 = s_engine_rekawica_004de234;
  uStack_3c = 0x4904b7;
  puStack_34 = (undefined1 *)thunk_FUN_0049e5c0();
  pcStack_38 = (char *)0x4904c0;
  thunk_FUN_0049e620();
  return iVar1;
}

