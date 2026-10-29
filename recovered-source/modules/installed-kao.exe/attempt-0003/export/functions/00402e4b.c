/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402e4b thunk_FUN_004af7f0
 * Signature and identifiers may be inferred. Body: 00402e4b-00402e4f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004af7f0(int param_1)

{
  char cVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  char acStack_40 [64];
  
  if (param_1 == 0) {
    uVar3 = 0xffffffff;
    pcVar5 = s_current_sav_004e01c8;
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
    pcVar6 = acStack_40;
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
  else {
    FUN_004b364e(acStack_40,s_kao_i_sav_004e01bc,param_1);
  }
  FUN_004b5573(acStack_40);
  (&DAT_00644f78)[param_1 * 0x11] = 1;
  if (0 < param_1) {
    _DAT_006473d4 = 1;
    piVar2 = &DAT_00644fbc;
    do {
      if (*piVar2 == 0) {
        _DAT_006473d4 = 0;
      }
      piVar2 = piVar2 + 0x11;
    } while ((int)piVar2 < 0x645220);
  }
  return;
}

