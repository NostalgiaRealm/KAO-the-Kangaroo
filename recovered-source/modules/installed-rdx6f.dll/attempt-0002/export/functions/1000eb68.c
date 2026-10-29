/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000eb68 FUN_1000eb68
 * Signature and identifiers may be inferred. Body: 1000eb68-1000eba9
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000eb68(uint param_1)

{
  DWORD *pDVar1;
  
  if ((param_1 < DAT_100e063c) &&
     ((*(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    return *(undefined4 *)((&DAT_100e0500)[(int)param_1 >> 5] + (param_1 & 0x1f) * 0x24);
  }
  pDVar1 = FUN_1000e938();
  *pDVar1 = 9;
  pDVar1 = FUN_1000e941();
  *pDVar1 = 0;
  return 0xffffffff;
}

