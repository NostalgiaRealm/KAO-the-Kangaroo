/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10002c85 FUN_10002c85
 * Signature and identifiers may be inferred. Body: 10002c85-10002cbd
 * Decompiler message: 
 */

void FUN_10002c85(void)

{
  byte bVar1;
  
  bVar1 = (byte)DAT_10015790 & 7;
  DAT_10015798 = DAT_10015798 >> bVar1 | DAT_10015798 << 8 - bVar1;
  DAT_1001579c = DAT_1001579c + (uint)DAT_10015798;
  DAT_100157a8 = 4;
  return;
}

