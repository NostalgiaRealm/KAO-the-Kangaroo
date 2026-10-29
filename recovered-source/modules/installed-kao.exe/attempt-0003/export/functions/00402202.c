/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402202 reviewed_ilt_target_0042ef90
 * Signature and identifiers may be inferred. Body: 00402202-00402206
 * Decompiler message: 
 */

void reviewed_ilt_target_0042ef90(char *param_1,char *param_2,int param_3)

{
  int iVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  
  iVar3 = 0;
  cVar2 = *param_1;
  while ((cVar2 != '\0' && (cVar2 != '.'))) {
    iVar1 = iVar3 + 1;
    iVar3 = iVar3 + 1;
    cVar2 = param_1[iVar1];
  }
  if ((param_1[iVar3] == '\0') || (param_3 != 0)) {
    param_1[iVar3] = '.';
    uVar4 = 0xffffffff;
    do {
      pcVar6 = param_2;
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      pcVar6 = param_2 + 1;
      cVar2 = *param_2;
      param_2 = pcVar6;
    } while (cVar2 != '\0');
    uVar4 = ~uVar4;
    pcVar6 = pcVar6 + -uVar4;
    pcVar7 = param_1 + iVar3 + 1;
    for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
      *(undefined4 *)pcVar7 = *(undefined4 *)pcVar6;
      pcVar6 = pcVar6 + 4;
      pcVar7 = pcVar7 + 4;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *pcVar7 = *pcVar6;
      pcVar6 = pcVar6 + 1;
      pcVar7 = pcVar7 + 1;
    }
  }
  return;
}

