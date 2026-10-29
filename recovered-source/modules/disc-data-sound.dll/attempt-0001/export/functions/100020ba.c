/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100020ba FUN_100020ba
 * Signature and identifiers may be inferred. Body: 100020ba-10002125
 * Decompiler message: 
 */

void FUN_100020ba(void)

{
  undefined **ppuVar1;
  
  ppuVar1 = (undefined **)&DAT_10007094;
  do {
    if (((((LPCRITICAL_SECTION)*ppuVar1 != (LPCRITICAL_SECTION)0x0) &&
         (ppuVar1 != &PTR_DAT_100070d8)) && (ppuVar1 != &PTR_DAT_100070c8)) &&
       ((ppuVar1 != &PTR_DAT_100070b8 && (ppuVar1 != &PTR_DAT_10007098)))) {
      DeleteCriticalSection((LPCRITICAL_SECTION)*ppuVar1);
      FUN_10003b25(*ppuVar1);
    }
    ppuVar1 = ppuVar1 + 1;
  } while ((int)ppuVar1 < 0x10007154);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_100070b8);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_100070c8);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_100070d8);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_10007098);
  return;
}

