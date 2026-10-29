/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040128a thunk_FUN_0049b070
 * Signature and identifiers may be inferred. Body: 0040128a-0040128e
 * Decompiler message: 
 */

void thunk_FUN_0049b070(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                       undefined4 param_5)

{
  int iVar1;
  
  if (DAT_005cce4c != 0) {
    thunk_FUN_0042ec60(s__s__i___FSEEK___not_suppoerted_i_004dee90,param_5,param_4);
  }
  iVar1 = FUN_004b443a(param_1,param_2,param_3);
  if (iVar1 != 0) {
    thunk_FUN_0042ec60(s__s__i___File_seek_error__ofs__i__004dee5c,param_5,param_4,param_2,param_3);
  }
  return;
}

