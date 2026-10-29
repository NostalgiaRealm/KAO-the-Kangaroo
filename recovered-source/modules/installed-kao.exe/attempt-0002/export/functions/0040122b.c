/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040122b thunk_FUN_00406ee0
 * Signature and identifiers may be inferred. Body: 0040122b-0040122f
 * Decompiler message: 
 */

void thunk_FUN_00406ee0(void)

{
  if (DAT_005ccf78 != 0) {
    (**(code **)(*DAT_004e4890 + 8))(DAT_004e4890);
    if (DAT_004e4870 != 0) {
      thunk_FUN_0049a740(DAT_004e4870,0x10b,s_C__Tate_Tatuator_denis_jsrc_adpc_004cd588);
    }
    if (DAT_004e488c != 0) {
      thunk_FUN_0049a740(DAT_004e488c,0x10c,s_C__Tate_Tatuator_denis_jsrc_adpc_004cd588);
    }
    CallDLL(DAT_004e4888);
  }
  return;
}

