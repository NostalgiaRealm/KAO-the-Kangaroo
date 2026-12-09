/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10005be7 FUN_10005be7
 * Signature and identifiers may be inferred. Body: 10005be7-10005c51
 * Decompiler message: 
 */

void FUN_10005be7(void)

{
  BOOL BVar1;
  
  if (DAT_1001595c != 0) {
    DAT_1001595c = 0;
    BVar1 = IsWindow(DAT_10015938);
    if (BVar1 != 0) {
      SendMessageA(DAT_10015938,0x10,0,0);
      while (BVar1 = IsWindow(DAT_10015938), BVar1 != 0) {
        FUN_10005b81();
      }
    }
  }
  return;
}

