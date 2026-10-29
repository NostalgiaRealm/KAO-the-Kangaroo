/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040318e thunk_FUN_00487870
 * Signature and identifiers may be inferred. Body: 0040318e-00403192
 * Decompiler message: 
 */

int thunk_FUN_00487870(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 uStack00000010;
  undefined4 uStack00000014;
  undefined4 uStack00000018;
  undefined4 auStack_a0 [24];
  undefined4 uStack_40;
  char *pcStack_3c;
  undefined1 *puStack_38;
  undefined4 *puStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 *puStack_28;
  char *pcStack_24;
  int iStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack00000010 = DAT_00578d24;
  uStack00000014 = DAT_00578d28;
  uStack00000018 = DAT_00578d2c;
  iStack_10 = 0;
  piVar1 = &DAT_0058d5c0;
  do {
    if (*piVar1 == 0) {
      (&DAT_0058d5c0)[iStack_10 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iStack_10 * 0xe0) = iStack_10;
      if (DAT_005ab27c < iStack_10) {
        DAT_005ab27c = iStack_10;
      }
      *(short *)(iStack_10 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_004878ca;
    }
    piVar1 = piVar1 + 0x38;
    iStack_10 = iStack_10 + 1;
  } while ((int)piVar1 < 0x5a95c0);
  pcStack_24 = s_Internal_Error__cannot_create_pa_004ddf24;
  puStack_28 = (undefined4 *)0x4878bb;
  thunk_FUN_0042ec60();
  iStack_10 = -1;
LAB_004878ca:
  pcStack_24 = (char *)0x1;
  puStack_28 = (undefined4 *)0x0;
  uStack_2c = 0;
  uStack_30 = 1;
  puStack_34 = (undefined4 *)&LAB_00401767;
  puStack_38 = &LAB_00401afa;
  iVar3 = iStack_10 * 0xe0;
  piVar1 = &DAT_0058d5a8 + iStack_10 * 0x38;
  puVar6 = auStack_a0;
  puVar4 = (undefined4 *)register0x00000010;
  for (iVar2 = 0x1a; puVar4 = puVar4 + 1, iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar6 = *puVar4;
    puVar6 = puVar6 + 1;
  }
  thunk_FUN_004794d0(piVar1,2,1);
  if (DAT_004dc850 == -1) {
    pcStack_24 = (char *)0x0;
    puStack_28 = (undefined4 *)0x0;
    uStack_2c = 0x43000000;
    uStack_30 = 0x43000000;
    puStack_34 = &DAT_00578d24;
    puStack_38 = (undefined1 *)0x1;
    pcStack_3c = s_engine_silnik_004de158;
    uStack_40 = 0x48793c;
    puStack_38 = (undefined1 *)thunk_FUN_0049e5c0();
    pcStack_3c = (char *)0x487945;
    DAT_004dc850 = thunk_FUN_0049e620();
  }
  if (DAT_004dc854 == -1) {
    pcStack_24 = (char *)0x0;
    puStack_28 = (undefined4 *)0x0;
    uStack_2c = 0x465b2000;
    uStack_30 = 0x465b2000;
    puStack_34 = &DAT_00578d24;
    puStack_38 = (undefined1 *)0x1;
    pcStack_3c = s_engine_otwsilnk_004de144;
    uStack_40 = 0x487974;
    puStack_38 = (undefined1 *)thunk_FUN_0049e5c0();
    pcStack_3c = (char *)0x48797d;
    DAT_004dc854 = thunk_FUN_0049e620();
  }
  uStack_2c = (&DAT_0058d610)[iStack_10 * 0x38];
  pcStack_24 = (char *)&param_1;
  puStack_28 = &uStack_c;
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  param_1 = 0x47800880;
  param_2 = 0x47800880;
  param_3 = 0x47800880;
  uStack_30 = 0x4879cb;
  thunk_FUN_00496c30();
  iVar2 = 1;
  (&DAT_0058d670)[iStack_10 * 0x38] = 1;
  if (1 < *(int *)(iVar3 + 0x58d5ac)) {
    iVar5 = 0x60;
    do {
      pcStack_24 = &DAT_0058d5c4 + iVar3;
      *(undefined4 *)(iVar5 + 0x54 + *(int *)(iVar3 + 0x58d5bc)) = 0xfffffffe;
      puStack_28 = (undefined4 *)(iVar5 + *(int *)(iVar3 + 0x58d5bc));
      uStack_2c = 0x487a0e;
      (*(code *)(&DAT_0058d5b4)[iStack_10 * 0x38])();
      iVar2 = iVar2 + 1;
      *piVar1 = *piVar1 + 1;
      iVar5 = iVar5 + 0x60;
    } while (iVar2 < *(int *)(iVar3 + 0x58d5ac));
  }
  *(undefined4 *)(&DAT_0058d630 + iVar3) = 0;
  *(undefined4 *)(&DAT_0058d644 + iVar3) = 0xfffffffe;
  return iStack_10;
}

