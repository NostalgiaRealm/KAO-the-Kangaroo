/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004016a4 thunk_FUN_004400f0
 * Signature and identifiers may be inferred. Body: 004016a4-004016a8
 * Decompiler message: 
 */

undefined4 thunk_FUN_004400f0(int param_1,uint param_2)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  
  iVar5 = 0;
  do {
    cVar1 = thunk_FUN_004a4b30(&DAT_005431b0,0x400);
    pcVar2 = (char *)(-(uint)(cVar1 != '\0') & 0x5431b0);
    if (pcVar2 == (char *)0x0) {
      if (0 < iVar5) {
        thunk_FUN_0043ffd0(s_unexpected_end_of_file__004d21ac);
      }
      return 0;
    }
    uVar3 = 0xffffffff;
    pcVar6 = pcVar2;
    do {
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      cVar1 = *pcVar6;
      pcVar6 = pcVar6 + 1;
    } while (cVar1 != '\0');
    uVar3 = ~uVar3;
    uVar4 = (uVar3 - 1) + iVar5;
    if (param_2 <= uVar4) {
      thunk_FUN_0043ffd0(s_line_has_more_than__i_characters_004d21c8,param_2 - 1);
    }
    if (pcVar2[uVar3 - 2] != '\\') {
      uVar3 = 0xffffffff;
      break;
    }
    pcVar6 = (char *)(param_1 + iVar5);
    iVar5 = uVar4 - 1;
    for (uVar4 = uVar3 - 2 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined4 *)pcVar6 = *(undefined4 *)pcVar2;
      pcVar2 = pcVar2 + 4;
      pcVar6 = pcVar6 + 4;
    }
    for (uVar3 = uVar3 - 2 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *pcVar6 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      pcVar6 = pcVar6 + 1;
    }
  } while( true );
  while( true ) {
    uVar3 = uVar3 - 1;
    pcVar6 = pcVar2 + 1;
    cVar1 = *pcVar2;
    pcVar2 = pcVar6;
    if (cVar1 == '\0') break;
    pcVar6 = pcVar2;
    if (uVar3 == 0) break;
  }
  uVar3 = ~uVar3;
  pcVar2 = pcVar6 + -uVar3;
  pcVar6 = (char *)(param_1 + iVar5);
  for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined4 *)pcVar6 = *(undefined4 *)pcVar2;
    pcVar2 = pcVar2 + 4;
    pcVar6 = pcVar6 + 4;
  }
  for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *pcVar6 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    pcVar6 = pcVar6 + 1;
  }
  return 1;
}

