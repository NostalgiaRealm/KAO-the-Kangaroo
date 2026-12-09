/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100065e5 FUN_100065e5
 * Signature and identifiers may be inferred. Body: 100065e5-10006623;10006629-1000663a
 * Decompiler message: 
 */

undefined1 __cdecl FUN_100065e5(int param_1)

{
  undefined1 uVar1;
  
  (*DAT_1001beb4)(param_1);
  if (*(char *)(param_1 + 1) == '\x01') {
    FUN_10003483((uint *)s__ASExcOK_1001606c);
    uVar1 = 0;
  }
  else {
    uVar1 = *(undefined1 *)(param_1 + 1);
  }
  return uVar1;
}

