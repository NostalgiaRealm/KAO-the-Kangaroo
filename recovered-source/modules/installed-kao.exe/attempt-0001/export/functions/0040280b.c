/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040280b thunk_FUN_0048a850
 * Signature and identifiers may be inferred. Body: 0040280b-0040280f
 * Decompiler message: 
 */

/* WARNING: Type propagation algorithm not settling */

int thunk_FUN_0048a850(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uStack00000010;
  undefined4 uStack00000014;
  undefined4 uStack00000018;
  undefined4 uVar5;
  undefined4 auStack_b4 [24];
  undefined4 uStack_54;
  char *pcStack_50;
  undefined1 *puStack_4c;
  code *pcStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  int *piStack_3c;
  int *piStack_38;
  int iStack_24;
  int iStack_20;
  int aiStack_1c [7];
  
  uStack00000010 = DAT_00578d24;
  uStack00000014 = DAT_00578d28;
  uStack00000018 = DAT_00578d2c;
  iStack_24 = 0;
  piVar1 = &DAT_0058d5c0;
  do {
    if (*piVar1 == 0) {
      (&DAT_0058d5c0)[iStack_24 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iStack_24 * 0xe0) = iStack_24;
      if (DAT_005ab27c < iStack_24) {
        DAT_005ab27c = iStack_24;
      }
      *(short *)(iStack_24 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0048a8aa;
    }
    piVar1 = piVar1 + 0x38;
    iStack_24 = iStack_24 + 1;
  } while ((int)piVar1 < 0x5a95c0);
  piStack_38 = (int *)s_Internal_Error__cannot_create_pa_004ddf24;
  piStack_3c = (int *)0x48a89b;
  thunk_FUN_0042ec60();
  iStack_24 = -1;
LAB_0048a8aa:
  piStack_38 = aiStack_1c;
  piStack_3c = &iStack_20;
  uStack_40 = 0x48a8ba;
  (*DAT_005ccdd0)();
  if ((iStack_20 == 0x1002) &&
     ((((aiStack_1c[0] == 0x4742 || (aiStack_1c[0] == 0x4744)) || (aiStack_1c[0] == 0x4749)) ||
      (aiStack_1c[0] == 0x4750)))) {
    piStack_38 = (int *)0x1;
    piStack_3c = (int *)0x0;
    uStack_40 = 0;
    uStack_44 = 6;
    pcStack_48 = thunk_FUN_00489800;
    puStack_4c = &LAB_004015ff;
    puVar4 = auStack_b4;
    puVar2 = (undefined4 *)register0x00000010;
    for (iVar3 = 0x1a; puVar2 = puVar2 + 1, iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar4 = *puVar2;
      puVar4 = puVar4 + 1;
    }
    uVar5 = 7;
  }
  else {
    piStack_38 = (int *)0x1;
    piStack_3c = (int *)0x0;
    uStack_40 = 0;
    uStack_44 = 0x10;
    pcStack_48 = thunk_FUN_00489800;
    puStack_4c = &LAB_004015ff;
    puVar4 = auStack_b4;
    puVar2 = (undefined4 *)register0x00000010;
    for (iVar3 = 0x1a; puVar2 = puVar2 + 1, iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar4 = *puVar2;
      puVar4 = puVar4 + 1;
    }
    uVar5 = 0x11;
  }
  iVar3 = iStack_24 * 0xe0;
  piVar1 = &DAT_0058d5a8 + iStack_24 * 0x38;
  thunk_FUN_004794d0(piVar1,uVar5,0);
  if (DAT_004dc850 == -1) {
    piStack_38 = (int *)0x0;
    piStack_3c = (int *)0x0;
    uStack_40 = 0x44800000;
    uStack_44 = 0x44800000;
    pcStack_48 = (code *)&DAT_00578d24;
    puStack_4c = DAT_0058d15c;
    pcStack_50 = (char *)0x48a9e6;
    DAT_004dc850 = thunk_FUN_0049e620();
  }
  if (DAT_004dc854 == -1) {
    piStack_38 = (int *)0x0;
    piStack_3c = (int *)0x0;
    uStack_40 = 0x44800000;
    uStack_44 = 0x44800000;
    pcStack_48 = (code *)&DAT_00578d24;
    puStack_4c = (undefined1 *)0x1;
    pcStack_50 = s_engine_snowb1_004de1e4;
    uStack_54 = 0x48aa15;
    puStack_4c = (undefined1 *)thunk_FUN_0049e5c0();
    pcStack_50 = (char *)0x48aa1e;
    DAT_004dc854 = thunk_FUN_0049e620();
  }
  piStack_38 = aiStack_1c + 1;
  *(undefined4 *)(&DAT_0058d644 + iVar3) = 0xfffffffe;
  uStack_40 = (&DAT_0058d610)[iStack_24 * 0x38];
  piStack_3c = aiStack_1c + 4;
  aiStack_1c[4] = 0xc7800880;
  aiStack_1c[5] = 0xc7800880;
  aiStack_1c[6] = 0xc7800880;
  aiStack_1c[1] = 0x47800880;
  aiStack_1c[2] = 0x47800880;
  aiStack_1c[3] = 0x47800880;
  uStack_44 = 0x48aa76;
  thunk_FUN_00496c30();
  puVar2 = &DAT_005a9fc0;
  do {
    puVar2[6] = param_1;
    puVar2[7] = param_2;
    puVar2[8] = param_3;
    *puVar2 = param_1;
    puVar2[1] = param_2;
    puVar2[2] = param_3;
    puVar4 = puVar2 + 10;
    puVar2[3] = param_1;
    puVar2[4] = param_2;
    puVar2[5] = param_3;
    puVar2[9] = 0xffffffff;
    puVar2 = puVar4;
  } while ((int)puVar4 < 0x5aa7b8);
  piStack_38 = (int *)(&DAT_0058d5c4 + iVar3);
  *(undefined4 *)(*(int *)(iVar3 + 0x58d5bc) + 0x54) = 0xfffffffe;
  piStack_3c = *(int **)(iVar3 + 0x58d5bc);
  uStack_40 = 0x48aadd;
  (*(code *)(&DAT_0058d5b4)[iStack_24 * 0x38])();
  piStack_38 = (int *)0x0;
  piStack_3c = (int *)0x0;
  uStack_40 = 0;
  uStack_44 = 0;
  *piVar1 = *piVar1 + 1;
  pcStack_48 = (code *)0x0;
  *(undefined4 *)(iVar3 + 0x58d63c) = 0;
  puStack_4c = (undefined1 *)0x1;
  *(undefined4 *)(&DAT_0058d630 + iVar3) = 0;
  pcStack_50 = s_engine_snowbl_004de17c;
  (&DAT_0058d670)[iStack_24 * 0x38] = 1;
  uStack_54 = 0x48ab10;
  puStack_4c = (undefined1 *)thunk_FUN_0049e5c0();
  pcStack_50 = (char *)0x48ab19;
  thunk_FUN_0049e620();
  return iStack_24;
}

