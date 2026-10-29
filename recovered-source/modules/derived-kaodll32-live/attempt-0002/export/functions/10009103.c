/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10009103 FUN_10009103
 * Signature and identifiers may be inferred. Body: 10009103-10009182
 * Decompiler message: 
 */

undefined4 FUN_10009103(void)

{
  undefined4 local_8;
  
  local_8 = 0;
  FUN_10003483((uint *)s___NTChkStart___10016480);
  if (DAT_10015754 == 0) {
    FUN_10008d4e();
    if (DAT_10017e00 == '\0') {
      return 1;
    }
    FUN_10003483((uint *)s___NTCDFound__10016494);
    *PTR_DAT_100156cc = DAT_10017e04;
    FUN_10008950();
    local_8 = FUN_10008f54();
    FUN_10008bf7();
  }
  FUN_1000835f();
  return local_8;
}

