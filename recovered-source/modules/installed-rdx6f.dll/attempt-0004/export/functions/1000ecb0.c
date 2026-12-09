/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ecb0 FUN_1000ecb0
 * Signature and identifiers may be inferred. Body: 1000ecb0-1000ecd1
 * Decompiler message: 
 */

void __cdecl FUN_1000ecb0(uint param_1)

{
  LeaveCriticalSection
            ((LPCRITICAL_SECTION)
             ((&DAT_100e0500)[(int)param_1 >> 5] + 0xc + (param_1 & 0x1f) * 0x24));
  return;
}

