/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009f81 FUN_10009f81
 * Signature and identifiers may be inferred. Body: 10009f81-10009fec
 * Decompiler message: 
 */

void FUN_10009f81(void)

{
  undefined **ppuVar1;
  
  ppuVar1 = (undefined **)&DAT_10020908;
  do {
    if (((((LPCRITICAL_SECTION)*ppuVar1 != (LPCRITICAL_SECTION)0x0) &&
         (ppuVar1 != &PTR_DAT_1002094c)) && (ppuVar1 != &PTR_DAT_1002093c)) &&
       ((ppuVar1 != &PTR_DAT_1002092c && (ppuVar1 != &PTR_DAT_1002090c)))) {
      DeleteCriticalSection((LPCRITICAL_SECTION)*ppuVar1);
      FUN_100073e0(*ppuVar1);
    }
    ppuVar1 = ppuVar1 + 1;
  } while ((int)ppuVar1 < 0x100209c8);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002092c);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002093c);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002094c);
  DeleteCriticalSection((LPCRITICAL_SECTION)PTR_DAT_1002090c);
  return;
}

