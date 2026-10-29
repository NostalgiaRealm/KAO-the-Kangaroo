/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100035d7 FUN_100035d7
 * Signature and identifiers may be inferred. Body: 100035d7-10003638
 * Decompiler message: 
 */

undefined4 FUN_100035d7(void)

{
  int iVar1;
  ushort *_Format;
  
  if ((DAT_1001592c == 0) || (iVar1 = FUN_10006231(), iVar1 == 0)) {
    FUN_10002d9e();
    FUN_10002918();
    _Format = FUN_100026ee((ushort *)s_EnCd_F_SP__0__10015cc0);
    _sprintf(s_F_SP__0__10017e38,(char *)_Format);
    FUN_10003483((uint *)s_F_SP__0__10017e38);
  }
  return 0;
}

