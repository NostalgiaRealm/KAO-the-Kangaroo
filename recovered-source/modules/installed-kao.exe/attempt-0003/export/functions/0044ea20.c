/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044ea20 reviewed_ilt_target_0044ea20
 * Signature and identifiers may be inferred. Body: 0044ea20-0044eb4d
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_0044ea20(int param_1)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  CHAR aCStack_800 [1024];
  CHAR aCStack_400 [1024];
  
  pcVar6 = (char *)(param_1 + 300);
  FUN_004b364e(aCStack_800,s_IDirectInput__CreateDevice____s_004d3a4c,pcVar6);
  OutputDebugStringA(aCStack_800);
  iVar2 = thunk_FUN_0044e770(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 8),
                             *(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10),0);
  if ((iVar2 != 0) && (DAT_0055a4e8 < 0x10)) {
    uVar4 = 0xffffffff;
    pcVar3 = pcVar6;
    do {
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    pcVar3 = _malloc(~uVar4 - 1);
    uVar4 = 0xffffffff;
    *(char **)(&DAT_0055a4f0 + DAT_0055a4e8 * 0x18) = pcVar3;
    do {
      pcVar7 = pcVar6;
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      pcVar7 = pcVar6 + 1;
      cVar1 = *pcVar6;
      pcVar6 = pcVar7;
    } while (cVar1 != '\0');
    uVar4 = ~uVar4;
    pcVar6 = pcVar7 + -uVar4;
    for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
      *(undefined4 *)pcVar3 = *(undefined4 *)pcVar6;
      pcVar6 = pcVar6 + 4;
      pcVar3 = pcVar3 + 4;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *pcVar3 = *pcVar6;
      pcVar6 = pcVar6 + 1;
      pcVar3 = pcVar3 + 1;
    }
    iVar2 = DAT_0055a4e8 * 0x18;
    *(undefined4 *)(&DAT_0055a4f4 + iVar2) = 4;
    *(undefined4 *)(&DAT_0055a4f8 + iVar2) = *(undefined4 *)(param_1 + 4);
    *(undefined4 *)(&DAT_0055a4fc + iVar2) = *(undefined4 *)(param_1 + 8);
    *(undefined4 *)(&DAT_0055a500 + iVar2) = *(undefined4 *)(param_1 + 0xc);
    *(undefined4 *)(&DAT_0055a504 + iVar2) = *(undefined4 *)(param_1 + 0x10);
    FUN_004b364e(aCStack_400,s_Device___s_found___004d3a30,*(undefined4 *)(&DAT_0055a4f0 + iVar2));
    OutputDebugStringA(aCStack_400);
    DAT_0055a4e8 = DAT_0055a4e8 + 1;
  }
  return 1;
}

