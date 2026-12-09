/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000eaf8 FUN_1000eaf8
 * Signature and identifiers may be inferred. Body: 1000eaf8-1000eb39
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000eaf8(uint param_1)

{
  DWORD *pDVar1;
  
  if ((param_1 < DAT_100e065c) &&
     ((*(byte *)((&DAT_100e0520)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    return *(undefined4 *)((&DAT_100e0520)[(int)param_1 >> 5] + (param_1 & 0x1f) * 0x24);
  }
  pDVar1 = FUN_1000e8c8();
  *pDVar1 = 9;
  pDVar1 = FUN_1000e8d1();
  *pDVar1 = 0;
  return 0xffffffff;
}

