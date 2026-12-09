/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10011d01 FUN_10011d01
 * Signature and identifiers may be inferred. Body: 10011d01-10011d5d
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10011d01(uint param_1)

{
  undefined4 uVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_100e065c) &&
     ((*(byte *)((&DAT_100e0520)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_1000ebe1(param_1);
    uVar1 = FUN_10011d5e(param_1);
    FUN_1000ec40(param_1);
    return uVar1;
  }
  pDVar2 = FUN_1000e8c8();
  *pDVar2 = 9;
  pDVar2 = FUN_1000e8d1();
  *pDVar2 = 0;
  return 0xffffffff;
}

