/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10006231 FUN_10006231
 * Signature and identifiers may be inferred. Body: 10006231-10006288
 * Decompiler message: 
 */

undefined4 FUN_10006231(void)

{
  undefined4 uVar1;
  
  if (DAT_1001592c == 0) {
    uVar1 = 0;
  }
  else {
    if (DAT_10015930 == 0) {
      (*DAT_1001beb0)();
      FreeLibrary(DAT_1001839c);
      DAT_10015930 = 1;
    }
    uVar1 = 1;
  }
  return uVar1;
}

