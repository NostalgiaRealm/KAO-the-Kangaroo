/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004019bf thunk_FUN_0049ccd0
 * Signature and identifiers may be inferred. Body: 004019bf-004019c3
 * Decompiler message: 
 */

void thunk_FUN_0049ccd0(int *param_1)

{
  int iVar1;
  
  if (DAT_005e3564 == 0) {
    iVar1 = (**(code **)(*param_1 + 8))(param_1);
    if (iVar1 != 0) {
      thunk_FUN_0042ec60(s_Cant_Release_sbuffer___004df1bc);
    }
  }
  return;
}

