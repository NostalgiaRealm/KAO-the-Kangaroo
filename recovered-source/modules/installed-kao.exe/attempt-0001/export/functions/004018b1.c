/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004018b1 thunk_FUN_00489530
 * Signature and identifiers may be inferred. Body: 004018b1-004018b5
 * Decompiler message: 
 */

int thunk_FUN_00489530(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 uStack00000010;
  undefined4 uStack00000014;
  undefined4 uStack00000018;
  undefined4 auStack_ac [24];
  undefined4 uStack_4c;
  char *pcStack_48;
  undefined1 *puStack_44;
  undefined4 *puStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 *puStack_34;
  char *pcStack_30;
  int iStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack00000010 = DAT_00578d24;
  uStack00000014 = DAT_00578d28;
  uStack00000018 = DAT_00578d2c;
  iStack_1c = 0;
  piVar1 = &DAT_0058d5c0;
  do {
    if (*piVar1 == 0) {
      (&DAT_0058d5c0)[iStack_1c * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iStack_1c * 0xe0) = iStack_1c;
      if (DAT_005ab27c < iStack_1c) {
        DAT_005ab27c = iStack_1c;
      }
      *(short *)(iStack_1c * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0048958a;
    }
    piVar1 = piVar1 + 0x38;
    iStack_1c = iStack_1c + 1;
  } while ((int)piVar1 < 0x5a95c0);
  pcStack_30 = s_Internal_Error__cannot_create_pa_004ddf24;
  puStack_34 = (undefined4 *)0x48957b;
  thunk_FUN_0042ec60();
  iStack_1c = -1;
LAB_0048958a:
  pcStack_30 = (char *)0x1;
  puStack_34 = (undefined4 *)0x0;
  uStack_38 = 0;
  uStack_3c = 0;
  puStack_40 = (undefined4 *)&LAB_004021c1;
  puStack_44 = &LAB_0040145b;
  iVar5 = iStack_1c * 0xe0;
  piVar1 = &DAT_0058d5a8 + iStack_1c * 0x38;
  puVar7 = auStack_ac;
  puVar6 = (undefined4 *)register0x00000010;
  for (iVar2 = 0x1a; puVar6 = puVar6 + 1, iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar7 = *puVar6;
    puVar7 = puVar7 + 1;
  }
  thunk_FUN_004794d0(piVar1,1,0);
  if (DAT_004dc850 == -1) {
    pcStack_30 = (char *)0x0;
    puStack_34 = (undefined4 *)0x0;
    uStack_38 = 0x44800000;
    uStack_3c = 0x44800000;
    puStack_40 = &DAT_00578d24;
    puStack_44 = (undefined1 *)0x1;
    pcStack_48 = s_engine_crock_004de18c;
    uStack_4c = 0x4895fa;
    puStack_44 = (undefined1 *)thunk_FUN_0049e5c0();
    pcStack_48 = (char *)0x489603;
    DAT_004dc850 = thunk_FUN_0049e620();
  }
  uStack_38 = (&DAT_0058d610)[iStack_1c * 0x38];
  pcStack_30 = (char *)&uStack_18;
  puStack_34 = &uStack_c;
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  uStack_18 = 0x47800880;
  uStack_14 = 0x47800880;
  uStack_10 = 0x47800880;
  uStack_3c = 0x489651;
  thunk_FUN_00496c30();
  DAT_005aaf9c = DAT_004dc884;
  iVar2 = DAT_004dc884 + 1;
  if (0 < iVar2) {
    puVar6 = &DAT_005ab07c;
    for (iVar3 = iVar2; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    DAT_0057d9a8 = param_1;
    DAT_0057d9ac = param_2;
    DAT_0057d9b0 = param_3;
    puVar6 = &DAT_0057d9a8;
    puVar7 = &DAT_0057d9b4;
    for (uVar4 = iVar2 * 0xc - 0xcU >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
  }
  iVar2 = 0;
  if (0 < *(int *)(iVar5 + 0x58d5ac)) {
    iVar3 = 0;
    do {
      pcStack_30 = &DAT_0058d5c4 + iVar5;
      *(undefined4 *)(*(int *)(iVar5 + 0x58d5bc) + 0x54 + iVar3) = 0xfffffffe;
      puStack_34 = (undefined4 *)(*(int *)(iVar5 + 0x58d5bc) + iVar3);
      uStack_38 = 0x4896da;
      (*(code *)(&DAT_0058d5b4)[iStack_1c * 0x38])();
      iVar2 = iVar2 + 1;
      *piVar1 = *piVar1 + 1;
      iVar3 = iVar3 + 0x60;
    } while (iVar2 < *(int *)(iVar5 + 0x58d5ac));
  }
  *(undefined4 *)(&DAT_0058d630 + iVar5) = 0;
  *(undefined4 *)(&DAT_0058d644 + iVar5) = 0xfffffffe;
  *(undefined4 *)(iVar5 + 0x58d63c) = 0;
  (&DAT_0058d670)[iStack_1c * 0x38] = 1;
  return iStack_1c;
}

