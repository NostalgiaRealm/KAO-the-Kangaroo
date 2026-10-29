/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004014c9 thunk_FUN_0049ce00
 * Signature and identifiers may be inferred. Body: 004014c9-004014cd
 * Decompiler message: 
 */

void thunk_FUN_0049ce00(int *param_1,undefined4 param_2)

{
  int iVar1;
  
  if (DAT_005e3564 == 0) {
    iVar1 = (**(code **)(*param_1 + 0x30))(param_1,0,0,param_2);
    if (iVar1 != 0) {
      thunk_FUN_0042ec60(s_Cant_play_sbuffer___004df134);
    }
  }
  return;
}

