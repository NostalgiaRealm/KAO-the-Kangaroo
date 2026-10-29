/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402a13 thunk_FUN_00464370
 * Signature and identifiers may be inferred. Body: 00402a13-00402a17
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * thunk_FUN_00464370(char *param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  char *pcVar4;
  char *pcVar5;
  
  if (DAT_00566c60 < 0x7d) {
    FUN_004b364e(param_1,s_underwater__i_anim__i_snowboard__004dc508,DAT_00565fb8,DAT_00565914,
                 DAT_005661c0,DAT_005658e0,(double)_DAT_00578de8,DAT_00566a28,
                 (double)SQRT(DAT_00578dc4 * DAT_00578dc4 +
                              _DAT_00578dc8 * _DAT_00578dc8 + DAT_00578dcc * DAT_00578dcc),
                 (double)_DAT_00578dd0,(double)DAT_00566088,(double)DAT_0056608c,
                 (double)_DAT_00566090);
    return param_1;
  }
  uVar2 = 0xffffffff;
  pcVar4 = s_player_is_stuck_004dc584;
  do {
    pcVar5 = pcVar4;
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    pcVar5 = pcVar4 + 1;
    cVar1 = *pcVar4;
    pcVar4 = pcVar5;
  } while (cVar1 != '\0');
  uVar2 = ~uVar2;
  pcVar4 = pcVar5 + -uVar2;
  pcVar5 = param_1;
  for (uVar3 = uVar2 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
    *(undefined4 *)pcVar5 = *(undefined4 *)pcVar4;
    pcVar4 = pcVar4 + 4;
    pcVar5 = pcVar5 + 4;
  }
  for (uVar2 = uVar2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *pcVar5 = *pcVar4;
    pcVar4 = pcVar4 + 1;
    pcVar5 = pcVar5 + 1;
  }
  return param_1;
}

