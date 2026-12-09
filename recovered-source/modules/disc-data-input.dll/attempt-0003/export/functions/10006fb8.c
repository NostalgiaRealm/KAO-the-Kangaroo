/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006fb8 FUN_10006fb8
 * Signature and identifiers may be inferred. Body: 10006fb8-10006ff9
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10006fb8(uint param_1)

{
  DWORD *pDVar1;
  
  if ((param_1 < DAT_1000ac20) &&
     ((*(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    return *(undefined4 *)((&DAT_1000ab20)[(int)param_1 >> 5] + (param_1 & 0x1f) * 0x24);
  }
  pDVar1 = FUN_1000617e();
  *pDVar1 = 9;
  pDVar1 = FUN_10006187();
  *pDVar1 = 0;
  return 0xffffffff;
}

