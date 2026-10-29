/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100074f6 FUN_100074f6
 * Signature and identifiers may be inferred. Body: 100074f6-10007552
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100074f6(uint param_1)

{
  undefined4 uVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_1000ac20) &&
     ((*(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_10006ffa(param_1);
    uVar1 = FUN_10007553(param_1);
    FUN_10007059(param_1);
    return uVar1;
  }
  pDVar2 = FUN_1000617e();
  *pDVar2 = 9;
  pDVar2 = FUN_10006187();
  *pDVar2 = 0;
  return 0xffffffff;
}

