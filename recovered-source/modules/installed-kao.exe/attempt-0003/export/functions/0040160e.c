/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040160e thunk_FUN_0049d800
 * Signature and identifiers may be inferred. Body: 0040160e-00401612
 * Decompiler message: 
 */

int thunk_FUN_0049d800(char *param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  char *pcVar7;
  undefined4 *puVar8;
  int iVar9;
  undefined4 *puVar10;
  char *pcVar11;
  undefined4 auStack_278 [5];
  undefined4 uStack_264;
  undefined1 *puStack_260;
  undefined4 *puStack_25c;
  undefined4 *puStack_258;
  undefined4 uStack_238;
  int iStack_234;
  int iStack_230;
  undefined4 auStack_22c [6];
  uint uStack_214;
  undefined2 uStack_20a;
  int iStack_204;
  undefined1 auStack_200 [512];
  
  if (DAT_005e3564 != 0) {
    return 0;
  }
  iVar9 = 0;
  pcVar7 = &DAT_005cd424;
  do {
    puStack_258 = (undefined4 *)0x49d82e;
    iVar2 = __strcmpi(pcVar7,param_1);
    if (iVar2 == 0) {
      (&DAT_005cd464)[iVar9 * 0x16] = 0;
      return iVar9;
    }
    pcVar7 = pcVar7 + 0x58;
    iVar9 = iVar9 + 1;
  } while ((int)pcVar7 < 0x5e3424);
  puStack_258 = (undefined4 *)auStack_200;
  puStack_25c = (undefined4 *)0x49d851;
  FUN_004b364e();
  iVar9 = 0;
  piVar3 = &DAT_005cd420;
  while (*piVar3 != 0) {
    piVar3 = piVar3 + 0x16;
    iVar9 = iVar9 + 1;
    if (0x5e341f < (int)piVar3) {
      thunk_FUN_0042ec60();
      return 0;
    }
  }
  uStack_214 = DAT_005ccf80;
  if (0x5621 < DAT_005ccf80) {
    uStack_214 = 0x5622;
  }
  uStack_20a = DAT_005ccf84;
  puStack_258 = auStack_22c;
  puStack_25c = &uStack_238;
  puStack_260 = auStack_200;
  uStack_264 = 0x49d8d6;
  thunk_FUN_004a64e0();
  iVar2 = 0;
  uVar5 = DAT_005e356c + iStack_204;
  while (0x700000 < uVar5) {
    thunk_FUN_0049d6c0();
    if (99 < iVar2) {
      thunk_FUN_0042ec60();
    }
    iVar2 = iVar2 + 1;
    uVar5 = DAT_005e356c + iStack_204;
  }
  (&DAT_005cd464)[iVar9 * 0x16] = 0;
  (&DAT_005cd468)[iVar9 * 0x16] = iStack_204;
  (&DAT_005cd46c)[iVar9 * 0x16] = param_2;
  DAT_005e356c = DAT_005e356c + (&DAT_005cd468)[iVar9 * 0x16];
  puVar8 = auStack_22c;
  puVar10 = auStack_278;
  for (iVar2 = 0xb; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar10 = *puVar8;
    puVar8 = puVar8 + 1;
    puVar10 = puVar10 + 1;
  }
  thunk_FUN_0049c940(&DAT_005cd418 + iVar9 * 0x16);
  thunk_FUN_0049cb60((&DAT_005cd418)[iVar9 * 0x16],0,uStack_238,iStack_204);
  uVar4 = 1;
  (&DAT_005cd420)[iVar9 * 0x16] = 1;
  if ((iStack_234 == 0) && (iStack_230 == 0)) {
    uVar4 = 0;
  }
  (&DAT_005cd41c)[iVar9 * 0x16] = uVar4;
  uVar5 = 0xffffffff;
  do {
    pcVar7 = param_1;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar7 = param_1 + 1;
    cVar1 = *param_1;
    param_1 = pcVar7;
  } while (cVar1 != '\0');
  uVar5 = ~uVar5;
  pcVar7 = pcVar7 + -uVar5;
  pcVar11 = &DAT_005cd424 + iVar9 * 0x58;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar11 = *(undefined4 *)pcVar7;
    pcVar7 = pcVar7 + 4;
    pcVar11 = pcVar11 + 4;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar11 = *pcVar7;
    pcVar7 = pcVar7 + 1;
    pcVar11 = pcVar11 + 1;
  }
  puStack_258 = (undefined4 *)uStack_238;
  puStack_25c = (undefined4 *)0x49d9e3;
  thunk_FUN_0049a740();
  return iVar9;
}

