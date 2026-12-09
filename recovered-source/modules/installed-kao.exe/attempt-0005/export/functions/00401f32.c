/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401f32 thunk_FUN_004401e0
 * Signature and identifiers may be inferred. Body: 00401f32-00401f36
 * Decompiler message: 
 */

int thunk_FUN_004401e0(char *param_1)

{
  int iVar1;
  
  iVar1 = __strcmpi(param_1,s_denis_004d2218);
  if ((iVar1 != 0) && (iVar1 = __strcmpi(param_1,s_penis_004d2210), iVar1 != 0)) {
    iVar1 = thunk_FUN_0040eb60(param_1);
    if (0 < iVar1) {
      return iVar1;
    }
    thunk_FUN_0043ffd0(s_character_not_found___s___004d21f0,param_1);
    return -1;
  }
  return 0;
}

