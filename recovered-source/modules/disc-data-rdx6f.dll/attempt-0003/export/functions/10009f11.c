/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10009f11 FUN_10009f11
 * Signature and identifiers may be inferred. Body: 10009f11-10009f7c
 * Decompiler message: 
 */

void FUN_10009f11(void)

{
  undefined **ppuVar1;
  
  ppuVar1 = (undefined **)&DAT_10020908;
  do {
    if (((((LPCRITICAL_SECTION)*ppuVar1 != (LPCRITICAL_SECTION)0x0) &&
         (ppuVar1 != &PTR_DAT_1002094c)) && (ppuVar1 != &PTR_DAT_1002093c)) &&
       ((ppuVar1 != &PTR_DAT_1002092c && (ppuVar1 != &PTR_DAT_1002090c)))) {
      DeleteCriticalSection((LPCRITICAL_SECTION)*ppuVar1);
      FUN_10007370(*ppuVar1);
    }
    ppuVar1 = ppuVar1 + 1;
  } while ((int)ppuVar1 < 0x100209c8);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002092c);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002093c);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002094c);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002090c);
  return;
}

