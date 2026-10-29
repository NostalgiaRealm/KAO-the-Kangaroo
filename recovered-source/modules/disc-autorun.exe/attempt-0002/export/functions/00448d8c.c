/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00448d8c FUN_00448d8c
 * Signature and identifiers may be inferred. Body: 00448d8c-00448dcc
 * Decompiler message: 
 */

LRESULT FUN_00448d8c(void)

{
  LRESULT LVar1;
  int in_stack_00000004;
  WPARAM in_stack_00000008;
  LPARAM in_stack_0000000c;
  
  LVar1 = CallNextHookEx(DAT_0047d7ec,in_stack_00000004,in_stack_00000008,in_stack_0000000c);
  if ((-1 < in_stack_00000004) && (DAT_0047d7d0 != 0)) {
    FUN_0044a0cc(DAT_0047d7d0,in_stack_0000000c);
  }
  return LVar1;
}

