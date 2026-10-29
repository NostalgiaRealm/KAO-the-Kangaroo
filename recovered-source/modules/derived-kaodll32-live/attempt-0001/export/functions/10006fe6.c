/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10006fe6 FUN_10006fe6
 * Signature and identifiers may be inferred. Body: 10006fe6-10007051
 * Decompiler message: 
 */

bool FUN_10006fe6(void)

{
  undefined1 uVar1;
  undefined3 extraout_var;
  uint local_8;
  
  FUN_1000659b(0x1001abb0,0x3c);
  DAT_1001abb0 = 0;
  DAT_1001abb2 = DAT_10017df0;
  FUN_10003483((uint *)s__ASHAInq_10016190);
  uVar1 = FUN_100065e5(0x1001abb0);
  local_8 = CONCAT31(extraout_var,uVar1) & 0xffff;
  return local_8 != 0;
}

