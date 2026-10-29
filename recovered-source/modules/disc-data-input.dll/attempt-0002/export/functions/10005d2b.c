/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005d2b FUN_10005d2b
 * Signature and identifiers may be inferred. Body: 10005d2b-10005d8f
 * Decompiler message: 
 */

int __cdecl FUN_10005d2b(uint param_1,char *param_2,uint param_3)

{
  int iVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_1000ac20) &&
     ((*(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_10006ffa(param_1);
    iVar1 = FUN_10005d90(param_1,param_2,param_3);
    FUN_10007059(param_1);
    return iVar1;
  }
  pDVar2 = FUN_1000617e();
  *pDVar2 = 9;
  pDVar2 = FUN_10006187();
  *pDVar2 = 0;
  return -1;
}

