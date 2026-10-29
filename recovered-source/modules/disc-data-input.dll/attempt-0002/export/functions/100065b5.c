/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100065b5 FUN_100065b5
 * Signature and identifiers may be inferred. Body: 100065b5-10006619
 * Decompiler message: 
 */

DWORD __cdecl FUN_100065b5(uint param_1,LONG param_2,DWORD param_3)

{
  DWORD DVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_1000ac20) &&
     ((*(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_10006ffa(param_1);
    DVar1 = FUN_1000661a(param_1,param_2,param_3);
    FUN_10007059(param_1);
    return DVar1;
  }
  pDVar2 = FUN_1000617e();
  *pDVar2 = 9;
  pDVar2 = FUN_10006187();
  *pDVar2 = 0;
  return 0xffffffff;
}

