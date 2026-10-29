/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000bc6c FUN_1000bc6c
 * Signature and identifiers may be inferred. Body: 1000bc6c-1000bcd0
 * Decompiler message: 
 */

int __cdecl FUN_1000bc6c(uint param_1,char *param_2,uint param_3)

{
  int iVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_100e065c) &&
     ((*(byte *)((&DAT_100e0520)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_1000ebe1(param_1);
    iVar1 = FUN_1000bcd1(param_1,param_2,param_3);
    FUN_1000ec40(param_1);
    return iVar1;
  }
  pDVar2 = FUN_1000e8c8();
  *pDVar2 = 9;
  pDVar2 = FUN_1000e8d1();
  *pDVar2 = 0;
  return -1;
}

