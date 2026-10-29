/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10004ab3 FUN_10004ab3
 * Signature and identifiers may be inferred. Body: 10004ab3-10004ad9;10004ae4-10004b0f;10004b15-10004b40;10004b46-10004b71;10004b77-10004b85
 * Decompiler message: 
 */

undefined * FUN_10004ab3(void)

{
  undefined *in_EAX;
  
  if (DAT_100156e4 != 0) {
    return in_EAX;
  }
  if (DAT_100156e8 == 0) {
    return FUN_10004c52;
  }
  if (DAT_10015700 == 0) {
    return FUN_10004d27;
  }
  if (DAT_10015704 == 0) {
    return FUN_10004d99;
  }
  return (undefined *)((uint)in_EAX & 0xffff0000);
}

