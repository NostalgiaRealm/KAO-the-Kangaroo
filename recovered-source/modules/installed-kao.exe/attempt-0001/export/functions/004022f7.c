/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004022f7 thunk_FUN_0049cd50
 * Signature and identifiers may be inferred. Body: 004022f7-004022fb
 * Decompiler message: 
 */

void thunk_FUN_0049cd50(int *param_1,undefined4 param_2)

{
  int iVar1;
  
  if (DAT_005e3564 == 0) {
    iVar1 = (**(code **)(*param_1 + 0x40))(param_1,param_2);
    if (iVar1 != 0) {
      thunk_FUN_0042ec60(s_Cant_Set_pan___004df2a0);
    }
  }
  return;
}

