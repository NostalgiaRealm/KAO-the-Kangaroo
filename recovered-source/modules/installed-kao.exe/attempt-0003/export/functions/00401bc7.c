/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401bc7 thunk_FUN_0045a960
 * Signature and identifiers may be inferred. Body: 00401bc7-00401bcb
 * Decompiler message: 
 */

void thunk_FUN_0045a960(undefined4 *param_1)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  char *pcVar9;
  int iStack_408;
  uint uStack_404;
  char acStack_400 [1024];
  
  uStack_404 = 0;
  if (param_1[2] != 0) {
    iStack_408 = 0;
    do {
      pcVar6 = (char *)(param_1[4] + iStack_408);
      uVar3 = 0xffffffff;
      pcVar7 = (char *)*param_1;
      do {
        pcVar9 = pcVar7;
        if (uVar3 == 0) break;
        uVar3 = uVar3 - 1;
        pcVar9 = pcVar7 + 1;
        cVar1 = *pcVar7;
        pcVar7 = pcVar9;
      } while (cVar1 != '\0');
      uVar3 = ~uVar3;
      pcVar7 = pcVar9 + -uVar3;
      pcVar9 = acStack_400;
      for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined4 *)pcVar9 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        pcVar9 = pcVar9 + 4;
      }
      for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
        *pcVar9 = *pcVar7;
        pcVar7 = pcVar7 + 1;
        pcVar9 = pcVar9 + 1;
      }
      uVar3 = 0xffffffff;
      pcVar7 = pcVar6;
      do {
        pcVar9 = pcVar7;
        if (uVar3 == 0) break;
        uVar3 = uVar3 - 1;
        pcVar9 = pcVar7 + 1;
        cVar1 = *pcVar7;
        pcVar7 = pcVar9;
      } while (cVar1 != '\0');
      uVar3 = ~uVar3;
      iVar5 = -1;
      pcVar7 = acStack_400;
      do {
        pcVar8 = pcVar7;
        if (iVar5 == 0) break;
        iVar5 = iVar5 + -1;
        pcVar8 = pcVar7 + 1;
        cVar1 = *pcVar7;
        pcVar7 = pcVar8;
      } while (cVar1 != '\0');
      pcVar7 = pcVar9 + -uVar3;
      pcVar9 = pcVar8 + -1;
      for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined4 *)pcVar9 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        pcVar9 = pcVar9 + 4;
      }
      for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
        *pcVar9 = *pcVar7;
        pcVar7 = pcVar7 + 1;
        pcVar9 = pcVar9 + 1;
      }
      uVar2 = thunk_FUN_0049e5c0(acStack_400,1);
      *(undefined4 *)(pcVar6 + 0xc) = uVar2;
      uVar2 = thunk_FUN_0049e5f0(uVar2);
      *(undefined4 *)(pcVar6 + 0x10) = uVar2;
      uStack_404 = uStack_404 + 1;
      iStack_408 = iStack_408 + 0x1c;
    } while (uStack_404 < (uint)param_1[2]);
  }
  return;
}

