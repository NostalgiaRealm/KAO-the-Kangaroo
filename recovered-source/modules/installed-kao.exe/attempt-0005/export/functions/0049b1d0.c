/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0049b1d0 reviewed_ilt_target_0049b1d0
 * Signature and identifiers may be inferred. Body: 0049b1d0-0049b217
 * Decompiler message: 
 */

int reviewed_ilt_target_0049b1d0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  if (DAT_005cce4c != 0) {
    thunk_FUN_0042ec60(s__s__i___FTELL___not_suppoerted_i_004def10,param_3,param_2);
  }
  iVar1 = FUN_004b44c6(param_1);
  if (iVar1 == -1) {
    thunk_FUN_0042ec60(s__s__i___File_get_position_error__004deee8,param_3,param_2);
    iVar1 = 0;
  }
  return iVar1;
}

