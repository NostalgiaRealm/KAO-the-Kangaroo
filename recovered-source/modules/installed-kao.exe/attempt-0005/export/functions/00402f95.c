/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f95 thunk_FUN_0044e0b0
 * Signature and identifiers may be inferred. Body: 00402f95-00402f99
 * Decompiler message: 
 */

void thunk_FUN_0044e0b0(int param_1)

{
  int iVar1;
  
  if (DAT_0055a7e4 != (int *)0x0) {
    (**(code **)(*DAT_0055a7e4 + 0x20))(DAT_0055a7e4);
    (**(code **)(*DAT_0055a7e4 + 8))(DAT_0055a7e4);
    DAT_0055a7e4 = (int *)0x0;
  }
  iVar1 = param_1 * 0x18;
  iVar1 = thunk_FUN_0044e770(*(undefined4 *)(&DAT_0055a4f8 + param_1 * 0x18),
                             *(undefined4 *)(&DAT_0055a4fc + iVar1),
                             *(undefined4 *)(&DAT_0055a500 + iVar1),
                             *(undefined4 *)(&DAT_0055a504 + iVar1),1);
  if (iVar1 == 0) {
    CallDLL(s_Joy_creation_error___004d374c);
  }
  return;
}

