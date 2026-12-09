/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401e6a reviewed_ilt_target_0049cdc0
 * Signature and identifiers may be inferred. Body: 00401e6a-00401e6e
 * Decompiler message: 
 */

void reviewed_ilt_target_0049cdc0(int *param_1,undefined4 param_2)

{
  int iVar1;
  
  if (DAT_005e3564 == 0) {
    iVar1 = (**(code **)(*param_1 + 0x24))(param_1,param_2);
    if (iVar1 != 0) {
      thunk_FUN_0042ec60(s_Cant_GetStatus_of_sound_buffer_004df2b4);
    }
  }
  return;
}

