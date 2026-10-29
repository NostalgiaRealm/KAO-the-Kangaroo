/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004015eb reviewed_ilt_target_0049ab20
 * Signature and identifiers may be inferred. Body: 004015eb-004015ef
 * Decompiler message: 
 */

int reviewed_ilt_target_0049ab20(char *param_1)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  char acStack_400 [1024];
  
  uVar4 = 0xffffffff;
  do {
    pcVar6 = param_1;
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    pcVar6 = param_1 + 1;
    cVar1 = *param_1;
    param_1 = pcVar6;
  } while (cVar1 != '\0');
  uVar4 = ~uVar4;
  pcVar6 = pcVar6 + -uVar4;
  pcVar7 = acStack_400;
  for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar6;
    pcVar6 = pcVar6 + 4;
    pcVar7 = pcVar7 + 4;
  }
  pcVar2 = acStack_400;
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *pcVar7 = *pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar7 = pcVar7 + 1;
  }
  while (acStack_400[0] != '\0') {
    if (*pcVar2 == '/') {
      *pcVar2 = '\\';
    }
    pcVar6 = pcVar2 + 1;
    pcVar2 = pcVar2 + 1;
    acStack_400[0] = *pcVar6;
  }
  uVar4 = 0;
  if (DAT_005ccf30 != 0) {
    iVar8 = 0;
    do {
      iVar3 = __strcmpi(acStack_400,(char *)(iVar8 + DAT_005cce50));
      if (iVar3 == 0) {
        return DAT_005cce50 + uVar4 * 100;
      }
      uVar4 = uVar4 + 1;
      iVar8 = iVar8 + 100;
    } while (uVar4 < DAT_005ccf30);
  }
  return 0;
}

