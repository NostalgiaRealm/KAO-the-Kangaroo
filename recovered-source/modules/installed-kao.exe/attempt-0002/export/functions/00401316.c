/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401316 thunk_FUN_00442ea0
 * Signature and identifiers may be inferred. Body: 00401316-0040131a
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00442ea0(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined1 auStack_400 [1024];
  
  if ((param_2 == 0) && (DAT_005cce4c == 0)) {
    FUN_004b364e(auStack_400,s__s_world__s_programs_log_004d291c,&DAT_00559ca0,param_1);
    DAT_0054c070 = FUN_004b4199(auStack_400,&DAT_004d2918);
    if (DAT_0054c070 == 0) {
      thunk_FUN_0042ec60(s_Cannot_create_file___s___004d28f8,auStack_400);
    }
    FUN_004b4122(DAT_0054c070,s___EventSys_build_Oct_9_2000__21__004d28c4);
  }
  else {
    DAT_0054c070 = 0;
  }
  DAT_00546db8 = 0;
  DAT_0054c060 = 0;
  DAT_005495d8 = 0;
  iVar1 = thunk_FUN_00441df0(&DAT_005455b4,&DAT_005495d4,0x200,param_1,s_prog_ini_def_004d28b4);
  iVar2 = thunk_FUN_00441df0(&DAT_00546dbc,&DAT_005495cc,0x200,param_1,s_prog_run_def_004d28a4);
  iVar1 = iVar1 + iVar2;
  if (DAT_0054c070 != 0) {
    if (iVar1 == 0) {
      FUN_004b4122(DAT_0054c070,s_Parsing_successfully_finished__004d2878);
      goto LAB_00442fa7;
    }
    FUN_004b4122(DAT_0054c070,s_Parsing_finished_with__i_error_s_004d2848,iVar1);
  }
  if (iVar1 != 0) {
    thunk_FUN_0042ec60(s_Parsing_Programs_failed___i_erro_004d2810,iVar1);
  }
LAB_00442fa7:
  puVar3 = &DAT_005495dc;
  for (iVar1 = 0x240; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  thunk_FUN_0042ebd0(s_EventSys___i_blocks___i_bytes_004d27e8,DAT_0054c074,DAT_0054c078);
  DAT_005495c4 = 0;
  _DAT_005431ac = 0;
  return;
}

