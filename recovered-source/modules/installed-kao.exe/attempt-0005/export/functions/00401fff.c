/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401fff thunk_FUN_0049aa00
 * Signature and identifiers may be inferred. Body: 00401fff-00402003
 * Decompiler message: 
 */

void thunk_FUN_0049aa00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,
                       undefined4 param_5)

{
  int iVar1;
  
  if (DAT_005cce4c != 0) {
    thunk_FUN_0042ec60(s__s__i___FWRITE___not_suppoerted_i_004ded08,param_5,param_4);
  }
  if (param_2 != 0) {
    iVar1 = FUN_004b3eeb(param_1,param_2,1,param_3);
    if (iVar1 == 0) {
      thunk_FUN_0042ec60(s__s__i___File_writing_failure__si_004decd8,param_5,param_4,param_2);
    }
  }
  return;
}

