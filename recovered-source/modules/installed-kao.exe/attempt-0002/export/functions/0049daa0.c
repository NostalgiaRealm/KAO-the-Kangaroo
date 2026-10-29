/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0049daa0 reviewed_ilt_target_0049daa0
 * Signature and identifiers may be inferred. Body: 0049daa0-0049db1d
 * Decompiler message: 
 */

void reviewed_ilt_target_0049daa0(int param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  
  if (DAT_005e3564 == 0) {
    iVar2 = (**(code **)(*(int *)(&DAT_005cd418)[param_1 * 0x16] + 8))
                      ((int *)(&DAT_005cd418)[param_1 * 0x16]);
    if (iVar2 != 0) {
      thunk_FUN_0042ec60(s_Cant_Release_sbuffer___004df1bc);
    }
    DAT_005e356c = DAT_005e356c - (&DAT_005cd468)[param_1 * 0x16];
    uVar3 = 0xffffffff;
    (&DAT_005cd420)[param_1 * 0x16] = 0;
    pcVar5 = &DAT_005e7d08;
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
    pcVar6 = &DAT_005cd424 + param_1 * 0x58;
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
  return;
}

