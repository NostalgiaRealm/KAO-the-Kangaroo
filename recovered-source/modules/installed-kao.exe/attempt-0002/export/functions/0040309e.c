/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040309e thunk_FUN_0044a5d0
 * Signature and identifiers may be inferred. Body: 0040309e-004030a2
 * Decompiler message: 
 */

void thunk_FUN_0044a5d0(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  undefined1 auStack_800 [1024];
  undefined1 auStack_400 [1024];
  
  DAT_00557d38 = 0;
  if ((DAT_005581a4 == 0) && (DAT_005581a8 == 0)) {
    if (DAT_005cce4c != 0) {
      thunk_FUN_0042ec60(s_Demo_Recording_is_not_available_i_004d3104);
    }
    iVar2 = __strcmpi(&DAT_005581f4,&DAT_0055a888);
    if (iVar2 != 0) {
      uVar3 = 0xffffffff;
      DAT_005582f4 = 0;
      pcVar5 = &DAT_0055a888;
      do {
        pcVar6 = pcVar5;
        if (uVar3 == 0) break;
        uVar3 = uVar3 - 1;
        pcVar6 = pcVar5 + 1;
        cVar1 = *pcVar5;
        pcVar5 = pcVar6;
      } while (cVar1 != '\0');
      uVar3 = ~uVar3;
      pcVar5 = pcVar6 + -uVar3;
      pcVar6 = &DAT_005581f4;
      for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
        pcVar5 = pcVar5 + 4;
        pcVar6 = pcVar6 + 4;
      }
      for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
        *pcVar6 = *pcVar5;
        pcVar5 = pcVar5 + 1;
        pcVar6 = pcVar6 + 1;
      }
    }
    while( true ) {
      DAT_005582f4 = DAT_005582f4 + 1;
      FUN_004b364e(auStack_800,s__s__i_dw2_004d30ec,&DAT_0055a888,DAT_005582f4);
      FUN_004b364e(auStack_400,s__s__s_004d30fc,&DAT_00559ca0,auStack_800);
      iVar2 = FUN_004b4199(auStack_400,&DAT_004d30f8);
      if (iVar2 == 0) break;
      FUN_004b40cc(iVar2);
    }
    thunk_FUN_00434190(auStack_800);
    thunk_FUN_00443340();
    DAT_005581a4 = 1;
  }
  return;
}

