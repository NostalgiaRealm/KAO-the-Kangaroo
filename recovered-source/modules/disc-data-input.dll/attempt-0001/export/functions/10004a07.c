/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004a07 FUN_10004a07
 * Signature and identifiers may be inferred. Body: 10004a07-10004a72
 * Decompiler message: 
 */

void FUN_10004a07(void)

{
  undefined **ppuVar1;
  
  ppuVar1 = (undefined **)&DAT_1000985c;
  do {
    if (((((LPCRITICAL_SECTION)*ppuVar1 != (LPCRITICAL_SECTION)0x0) &&
         (ppuVar1 != &PTR_DAT_100098a0)) && (ppuVar1 != &PTR_DAT_10009890)) &&
       ((ppuVar1 != &PTR_DAT_10009880 && (ppuVar1 != &PTR_DAT_10009860)))) {
      DeleteCriticalSection((LPCRITICAL_SECTION)*ppuVar1);
      FUN_100067bc(*ppuVar1);
    }
    ppuVar1 = ppuVar1 + 1;
  } while ((int)ppuVar1 < 0x1000991c);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_10009880);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_10009890);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_100098a0);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_10009860);
  return;
}

