/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005386 FUN_10005386
 * Signature and identifiers may be inferred. Body: 10005386-100053a3
 * Decompiler message: 
 */

void FUN_10005386(void)

{
  FUN_10004a07();
  if (DAT_10009920 != 0xffffffff) {
    TlsFree(DAT_10009920);
    DAT_10009920 = 0xffffffff;
  }
  return;
}

