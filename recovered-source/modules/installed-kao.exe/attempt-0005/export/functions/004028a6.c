/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004028a6 thunk_FUN_0043f220
 * Signature and identifiers may be inferred. Body: 004028a6-004028aa
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043f220(undefined4 param_1,int param_2)

{
  char *pcVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  undefined4 *puVar9;
  char acStack_100 [256];
  
  FUN_004b364e(acStack_100,s_vBonus__s__004d1e9c,(&DAT_00545db4)[param_2]);
  pcVar6 = (char *)&DAT_005495dc;
  do {
    pcVar1 = pcVar6 + 0x100;
    uVar3 = 0xffffffff;
    pcVar7 = pcVar1;
    do {
      pcVar8 = pcVar7;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar8 = pcVar7 + 1;
      cVar2 = *pcVar7;
      pcVar7 = pcVar8;
    } while (cVar2 != '\0');
    uVar3 = ~uVar3;
    pcVar7 = pcVar8 + -uVar3;
    for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined4 *)pcVar6 = *(undefined4 *)pcVar7;
      pcVar7 = pcVar7 + 4;
      pcVar6 = pcVar6 + 4;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *pcVar6 = *pcVar7;
      pcVar7 = pcVar7 + 1;
      pcVar6 = pcVar6 + 1;
    }
    pcVar6 = pcVar1;
    if ((char *)0x549ddb < pcVar1) {
      puVar9 = &DAT_00549ddc;
      for (iVar5 = 0x40; iVar5 != 0; iVar5 = iVar5 + -1) {
        *puVar9 = 0;
        puVar9 = puVar9 + 1;
      }
      _strncpy((char *)&DAT_00549ddc,acStack_100,0xff);
      reviewed_ilt_target_0044cf00((&DAT_00545db4)[param_2]);
      return 1;
    }
  } while( true );
}

