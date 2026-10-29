/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011d71 FUN_10011d71
 * Signature and identifiers may be inferred. Body: 10011d71-10011dcd
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10011d71(uint param_1)

{
  undefined4 uVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_100e063c) &&
     ((*(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_1000ec51(param_1);
    uVar1 = FUN_10011dce(param_1);
    FUN_1000ecb0(param_1);
    return uVar1;
  }
  pDVar2 = FUN_1000e938();
  *pDVar2 = 9;
  pDVar2 = FUN_1000e941();
  *pDVar2 = 0;
  return 0xffffffff;
}

