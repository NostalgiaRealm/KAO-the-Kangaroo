/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401640 thunk_FUN_0048b550
 * Signature and identifiers may be inferred. Body: 00401640-00401644
 * Decompiler message: 
 */

int thunk_FUN_0048b550(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 auStack_9c [26];
  code *pcStack_34;
  code *pcStack_30;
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
      goto LAB_0048b586;
    }
    piVar3 = piVar3 + 0x38;
    iVar1 = iVar1 + 1;
  } while ((int)piVar3 < 0x5a95c0);
  pcStack_20 = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_24 = 0x48b580;
  thunk_FUN_0042ec60();
  iVar1 = -1;
LAB_0048b586:
  pcStack_20 = (char *)0x1;
  uStack_24 = 0;
  uStack_28 = 0;
  uStack_2c = 0;
  pcStack_30 = thunk_FUN_0048b140;
  pcStack_34 = reviewed_ilt_target_0048b200;
  iVar5 = iVar1 * 0xe0;
  puVar7 = auStack_9c;
  puVar6 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar6 = puVar6 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar7 = *puVar6;
    puVar7 = puVar7 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar1 * 0x38,1,1);
  *(undefined4 *)(&DAT_0058d5f8 + iVar5) = 0;
  thunk_FUN_004991f0();
  uVar2 = __ftol();
  *(undefined4 *)(&DAT_0058d630 + iVar5) = uVar2;
  uStack_c = 0xc7800880;
  uStack_8 = 0xc7800880;
  uStack_4 = 0xc7800880;
  param_1 = 0x47800880;
  param_2 = 0x47800880;
  param_3 = 0x47800880;
  thunk_FUN_00496c30((&DAT_0058d610)[iVar1 * 0x38],&uStack_c,&param_1);
  if (*(int *)(&DAT_0058d60c + iVar5) != 0) {
    (&DAT_0058d670)[iVar1 * 0x38] = 1;
  }
  return iVar1;
}

