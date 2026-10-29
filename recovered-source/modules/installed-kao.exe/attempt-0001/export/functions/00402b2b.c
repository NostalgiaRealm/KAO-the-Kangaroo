/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402b2b thunk_FUN_00480110
 * Signature and identifiers may be inferred. Body: 00402b2b-00402b2f
 * Decompiler message: 
 */

int thunk_FUN_00480110(void)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 in_stack_00000038;
  undefined4 auStack_a8 [24];
  undefined4 uStack_48;
  char *pcStack_44;
  undefined1 *puStack_40;
  code *pcStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  char *pcStack_30;
  char *pcStack_2c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  pcStack_2c = (char *)in_stack_00000038;
  pcStack_30 = s_Bonus_number__d_004de0dc;
  uStack_34 = 0;
  uStack_38 = 0x480128;
  thunk_FUN_0040b1d0();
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
      goto LAB_0048015a;
    }
    piVar3 = piVar3 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar3 < 0x5a95c0);
  pcStack_2c = s_Internal_Error__cannot_create_pa_004ddf24;
  pcStack_30 = (char *)0x480154;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_0048015a:
  pcStack_2c = (char *)0x0;
  pcStack_30 = (char *)0x0;
  uStack_34 = 0;
  uStack_38 = 6;
  pcStack_3c = thunk_FUN_0047fd20;
  puStack_40 = &LAB_00402ced;
  puVar6 = auStack_a8;
  puVar5 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar5 = puVar5 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *puVar5;
    puVar6 = puVar6 + 1;
  }
  *(undefined4 *)(&DAT_0058d638 + iVar1 * 0xe0) = 2;
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,6,1);
  *(undefined4 *)(&DAT_0058d62c + iVar1 * 0xe0) = 0x1e;
  uVar2 = thunk_FUN_00499e10();
  (&DAT_0058d640)[iVar1 * 0x38] = uVar2;
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  uStack_18 = 0x47800880;
  uStack_14 = 0x47800880;
  uStack_10 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar1 * 0x38],&uStack_c,&uStack_18);
  switch(in_stack_00000038) {
  case 0:
    pcStack_2c = (char *)0x0;
    pcStack_30 = (char *)0x0;
    uStack_34 = 0;
    uStack_38 = 0;
    pcStack_3c = (code *)0x0;
    puStack_40 = (undefined1 *)DAT_0058d10c;
    pcStack_44 = (char *)0x480255;
    thunk_FUN_0049e620();
    return iVar1;
  case 1:
  case 4:
    pcStack_2c = (char *)0x0;
    pcStack_30 = (char *)0x0;
    uStack_34 = 0;
    uStack_38 = 0;
    pcStack_3c = (code *)0x0;
    puStack_40 = (undefined1 *)DAT_004dc870;
    pcStack_44 = (char *)0x4802b7;
    thunk_FUN_0049e620();
    return iVar1;
  case 2:
    pcStack_44 = s_engine_zycie_004cee38;
    break;
  case 3:
    pcStack_2c = (char *)0x0;
    pcStack_30 = (char *)0x0;
    uStack_34 = 0;
    uStack_38 = 0;
    pcStack_3c = (code *)0x0;
    puStack_40 = (undefined1 *)DAT_004dc874;
    pcStack_44 = (char *)0x4802f0;
    thunk_FUN_0049e620();
    return iVar1;
  case 5:
    pcStack_44 = s_engine_pglove_004de0cc;
    break;
  case 6:
    pcStack_44 = s_engine_coin_big_004de0b8;
    break;
  case 7:
    pcStack_44 = s_engine_freeze_004de0a8;
    break;
  case 8:
    pcStack_44 = s_engine_qmark_004de098;
    break;
  case 9:
  case 10:
    pcStack_44 = s_engine_speedup_004de084;
    break;
  default:
    goto switchD_00480238_caseD_b;
  case 0xfe:
    pcStack_44 = s_engine_flaga_004de074;
  }
  pcStack_2c = (char *)0x0;
  pcStack_30 = (char *)0x0;
  uStack_34 = 0;
  uStack_38 = 0;
  pcStack_3c = (code *)0x0;
  puStack_40 = (undefined1 *)0x1;
  uStack_48 = 0x480372;
  puStack_40 = (undefined1 *)thunk_FUN_0049e5c0();
  pcStack_44 = (char *)0x48037b;
  thunk_FUN_0049e620();
switchD_00480238_caseD_b:
  return iVar1;
}

