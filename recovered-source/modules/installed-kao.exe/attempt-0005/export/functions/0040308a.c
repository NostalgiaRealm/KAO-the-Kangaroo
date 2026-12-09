/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040308a thunk_FUN_0041c930
 * Signature and identifiers may be inferred. Body: 0040308a-0040308e
 * Decompiler message: 
 */

void thunk_FUN_0041c930(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 auStack_e4 [22];
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 *puStack_84;
  int iStack_80;
  char *pcStack_7c;
  undefined4 auStack_68 [6];
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_20;
  
  pcStack_7c = (char *)0x0;
  iStack_80 = param_1;
  puStack_84 = (undefined4 *)0x41c943;
  thunk_FUN_00408660();
  iVar4 = 0;
  do {
    pcStack_7c = s_boss_elect_004cf228;
    s_boss_elect_004cf228[10] = (char)iVar4 + '1';
    iStack_80 = 0x41c95d;
    iVar1 = thunk_FUN_00492000();
    if (iVar1 == -1) {
      pcStack_7c = s_TY_chuju__jak_dajesz_bossa_ufoka_004cf2a8;
      iStack_80 = 0x41c96f;
      thunk_FUN_0042ec60();
    }
    pcStack_7c = s_boss_elect_004cf228;
    iStack_80 = 0x41c97c;
    iVar1 = thunk_FUN_00491f80();
    if (iVar1 == -1) {
      return;
    }
    pcStack_7c = (char *)auStack_68;
    puStack_84 = (undefined4 *)0x41c995;
    iStack_80 = iVar1;
    iVar2 = thunk_FUN_00477220();
    if (iVar2 == 0) {
      return;
    }
    pcStack_7c = (char *)0x0;
    uStack_20 = 0;
    uStack_50 = *(undefined4 *)(param_1 + 0x178);
    uStack_4c = *(undefined4 *)(param_1 + 0x17c);
    uStack_48 = *(undefined4 *)(param_1 + 0x180);
    puVar5 = auStack_68;
    puVar6 = auStack_e4;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar6 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar6 = puVar6 + 1;
    }
    thunk_FUN_00477190(iVar1);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 4);
  if (*(int *)(param_1 + 0x250) == -1) {
    auStack_68[0] = 0;
    pcStack_7c = (char *)0x0;
    puStack_84 = auStack_68;
    iStack_80 = 0;
    auStack_68[1] = 0;
    uStack_88 = 0x10;
    auStack_68[2] = 0;
    uStack_34 = 0;
    uStack_30 = 0;
    uStack_20 = 0;
    uStack_8c = 0x41ca2d;
    uVar3 = thunk_FUN_004764e0();
    *(undefined4 *)(param_1 + 0x250) = uVar3;
  }
  iStack_80 = *(undefined4 *)(param_1 + 0x250);
  pcStack_7c = (char *)auStack_68;
  puStack_84 = (undefined4 *)0x41ca4b;
  iVar4 = thunk_FUN_00477220();
  if (iVar4 != 0) {
    pcStack_7c = (char *)0x0;
    uStack_20 = 0;
    auStack_68[0] = *(undefined4 *)(param_1 + 0x178);
    uVar3 = *(undefined4 *)(param_1 + 0x250);
    auStack_68[1] = *(undefined4 *)(param_1 + 0x17c);
    auStack_68[2] = *(undefined4 *)(param_1 + 0x180);
    puVar5 = auStack_68;
    puVar6 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar6 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar6 = puVar6 + 1;
    }
    thunk_FUN_00477190(uVar3);
  }
  return;
}

