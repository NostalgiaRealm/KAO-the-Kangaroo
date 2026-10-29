/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100082f5 FUN_100082f5
 * Signature and identifiers may be inferred. Body: 100082f5-1000835e
 * Decompiler message: 
 */

ushort FUN_100082f5(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  for (uVar1 = 0; uVar1 < 0x400; uVar1 = uVar1 + 1) {
    uVar2 = *(ushort *)(&DAT_100183f0 + (uint)uVar1 * 2) ^ uVar2;
  }
  return uVar2;
}

