/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401e3d thunk_FUN_00451a30
 * Signature and identifiers may be inferred. Body: 00401e3d-00401e41
 * Decompiler message: 
 */

void thunk_FUN_00451a30(char *param_1,char *param_2,char *param_3)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  char *pcVar6;
  undefined4 *puVar7;
  char acStack_24 [36];
  
  thunk_FUN_00451940();
  pcVar6 = param_3;
  if (param_3 == (char *)0x0) {
    pcVar6 = s_<null>_004d4e38;
  }
  pcVar3 = param_1;
  if (param_1 == (char *)0x0) {
    pcVar3 = s_<null>_004d4e38;
  }
  pcVar2 = param_2;
  if (param_2 == (char *)0x0) {
    pcVar2 = s_<null>_004d4e38;
  }
  thunk_FUN_0042ebd0(s_Load__dem__s__lev__s__sav__s_004d4e14,pcVar2,pcVar3,pcVar6);
  thunk_FUN_00451ed0(param_1);
  if (param_3 != (char *)0x0) {
    thunk_FUN_004a4310(param_3);
  }
  if (param_2 != (char *)0x0) {
    thunk_FUN_00434880(acStack_24,param_2);
    param_1 = acStack_24;
  }
  puVar7 = (undefined4 *)&DAT_0055a888;
  for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar7 = 0;
    puVar7 = puVar7 + 1;
  }
  *(undefined1 *)puVar7 = 0;
  _strncpy(&DAT_0055a888,param_1,0x20);
  (*DAT_005ccd9c)(0);
  FUN_00401d34();
  thunk_FUN_00448490();
  thunk_FUN_00453d60();
  thunk_FUN_00493ef0();
  thunk_FUN_0045b0b0(param_1);
  thunk_FUN_00461220();
  thunk_FUN_00419260();
  uVar5 = 0xffffffff;
  pcVar6 = param_1;
  do {
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    cVar1 = *pcVar6;
    pcVar6 = pcVar6 + 1;
  } while (cVar1 != '\0');
  if (0x20 < ~uVar5 - 1) {
    thunk_FUN_0042ec60(s__s__level_name_too_long__004d4df4,param_1);
  }
  thunk_FUN_004549c0(param_1);
  thunk_FUN_004a2ac0();
  thunk_FUN_0040e460(param_1);
  thunk_FUN_00475a20();
  thunk_FUN_00475260(param_1);
  thunk_FUN_004a4680();
  thunk_FUN_004936d0(param_1);
  thunk_FUN_00442ea0(param_1,DAT_00635110);
  if (DAT_0055a0c8 != 0) {
    thunk_FUN_00457860();
  }
  thunk_FUN_004441a0();
  thunk_FUN_00410560();
  thunk_FUN_0049ffc0();
  thunk_FUN_00428ac0();
  DAT_0055a8ac = thunk_FUN_0049e5c0(s_engine_wybuch_004d4de4,1);
  DAT_0055a8b0 = thunk_FUN_0049e5c0(s_engine_xpld_004d4dd4,1);
  thunk_FUN_00447f50();
  DAT_0055a8b4 = 1;
  thunk_FUN_00453f40(0);
  if (DAT_0055a0c8 != 0) {
    iVar4 = FUN_004c0fb0(param_1,s_movie_004d3144,5);
    if (iVar4 != 0) {
      thunk_FUN_00457ad0(0x7d,0);
    }
  }
  thunk_FUN_00460600();
  thunk_FUN_00448490();
  thunk_FUN_0041bd90();
  DAT_00566b74 = DAT_00645224;
  puVar7 = (undefined4 *)&DAT_0055a888;
  for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar7 = 0;
    puVar7 = puVar7 + 1;
  }
  DAT_004daad8 = 1;
  *(undefined1 *)puVar7 = 0;
  _strncpy(&DAT_0055a888,param_1,0x20);
  thunk_FUN_00443340();
  if (param_2 != (char *)0x0) {
    thunk_FUN_004349f0();
    DAT_005581a8 = 1;
    return;
  }
  DAT_005581a8 = 0;
  return;
}

