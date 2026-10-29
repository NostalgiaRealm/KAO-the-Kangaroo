/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004026b2 thunk_FUN_0048caa0
 * Signature and identifiers may be inferred. Body: 004026b2-004026b6
 * Decompiler message: 
 */

/* WARNING: Type propagation algorithm not settling */

int thunk_FUN_0048caa0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                      undefined4 param_5,undefined4 param_6)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 auStack_a8 [24];
  undefined4 uStack_48;
  char *pcStack_44;
  undefined1 *puStack_40;
  code *pcStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  int *piStack_30;
  int *piStack_2c;
  int iStack_18;
  int iStack_14;
  int aiStack_10 [4];
  
  piStack_2c = aiStack_10;
  piStack_30 = &iStack_14;
  uStack_34 = 0x48cab7;
  (*DAT_005ccdd0)();
  param_5 = DAT_00578d28;
  param_6 = DAT_00578d2c;
  param_4 = DAT_00578d24;
  iStack_18 = 0;
  piVar3 = &DAT_0058d5c0;
  do {
    if (*piVar3 == 0) {
      (&DAT_0058d5c0)[iStack_18 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iStack_18 * 0xe0) = iStack_18;
      if (DAT_005ab27c < iStack_18) {
        DAT_005ab27c = iStack_18;
      }
      *(short *)(iStack_18 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0048cb0d;
    }
    piVar3 = piVar3 + 0x38;
    iStack_18 = iStack_18 + 1;
  } while ((int)piVar3 < 0x5a95c0);
  piStack_2c = (int *)s_Internal_Error__cannot_create_pa_004ddf24;
  piStack_30 = (int *)0x48cafe;
  thunk_FUN_0042ec60();
  iStack_18 = -1;
LAB_0048cb0d:
  if ((iStack_14 == 0x1002) && ((aiStack_10[0] == 0x4742 || (aiStack_10[0] == 0x4750)))) {
    piStack_2c = (int *)0x1;
    piStack_30 = (int *)0x0;
    uStack_34 = 0;
    uStack_38 = 3;
    pcStack_3c = thunk_FUN_0048c070;
    puStack_40 = &LAB_00401c2b;
    puVar6 = auStack_a8;
    puVar4 = (undefined4 *)register0x00000010;
    for (iVar5 = 0x1a; puVar4 = puVar4 + 1, iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = *puVar4;
      puVar6 = puVar6 + 1;
    }
    uVar7 = 4;
  }
  else {
    piStack_2c = (int *)0x1;
    piStack_30 = (int *)0x0;
    uStack_34 = 0;
    uStack_38 = 0x10;
    pcStack_3c = thunk_FUN_0048c070;
    puStack_40 = &LAB_00401c2b;
    puVar6 = auStack_a8;
    puVar4 = (undefined4 *)register0x00000010;
    for (iVar5 = 0x1a; puVar4 = puVar4 + 1, iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = *puVar4;
      puVar6 = puVar6 + 1;
    }
    uVar7 = 0x11;
  }
  iVar5 = iStack_18 * 0xe0;
  piVar3 = &DAT_0058d5a8 + iStack_18 * 0x38;
  thunk_FUN_004794d0(piVar3,uVar7,0);
  if (DAT_004dc850 == -1) {
    piStack_2c = (int *)0x0;
    piStack_30 = (int *)0x0;
    uStack_34 = 0x44800000;
    uStack_38 = 0x44800000;
    pcStack_3c = (code *)&DAT_00578d24;
    puStack_40 = DAT_0058d15c;
    pcStack_44 = (char *)0x48cc20;
    DAT_004dc850 = thunk_FUN_0049e620();
  }
  uStack_34 = (&DAT_0058d610)[iStack_18 * 0x38];
  piStack_2c = &param_1;
  piStack_30 = aiStack_10 + 1;
  aiStack_10[1] = 0xc7800880;
  aiStack_10[2] = 0xc7800880;
  aiStack_10[3] = 0xc7800880;
  param_1 = 0x47800880;
  param_2 = 0x47800880;
  param_3 = 0x47800880;
  uStack_38 = 0x48cc6e;
  thunk_FUN_00496c30();
  uVar2 = DAT_00578d2c;
  uVar1 = DAT_00578d28;
  uVar7 = DAT_00578d24;
  puVar4 = &DAT_005a9fc0;
  do {
    puVar4[6] = uVar7;
    puVar4[7] = uVar1;
    puVar4[8] = uVar2;
    *puVar4 = uVar7;
    puVar4[1] = uVar1;
    puVar4[2] = uVar2;
    puVar6 = puVar4 + 10;
    puVar4[3] = uVar7;
    puVar4[4] = uVar1;
    puVar4[5] = uVar2;
    puVar4[9] = 0xffffffff;
    puVar4 = puVar6;
  } while ((int)puVar6 < 0x5aa7b8);
  piStack_2c = (int *)(&DAT_0058d5c4 + iVar5);
  *(undefined4 *)(*(int *)(iVar5 + 0x58d5bc) + 0x54) = 0xfffffffe;
  piStack_30 = *(int **)(iVar5 + 0x58d5bc);
  uStack_34 = 0x48ccdc;
  (*(code *)(&DAT_0058d5b4)[iStack_18 * 0x38])();
  piStack_2c = (int *)0x0;
  piStack_30 = (int *)0x0;
  uStack_34 = 0;
  *piVar3 = *piVar3 + 1;
  uStack_38 = 0;
  *(undefined4 *)(iVar5 + 0x58d63c) = 0;
  pcStack_3c = (code *)0x0;
  *(undefined4 *)(&DAT_0058d630 + iVar5) = 0;
  puStack_40 = (undefined1 *)0x1;
  (&DAT_0058d670)[iStack_18 * 0x38] = 1;
  pcStack_44 = s_engine_snowbl_004de17c;
  *(undefined4 *)(&DAT_0058d644 + iVar5) = 0xfffffffe;
  uStack_48 = 0x48cd15;
  puStack_40 = (undefined1 *)thunk_FUN_0049e5c0();
  pcStack_44 = (char *)0x48cd1e;
  thunk_FUN_0049e620();
  return iStack_18;
}

