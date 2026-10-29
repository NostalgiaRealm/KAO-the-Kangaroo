/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10003469 FUN_10003469
 * Signature and identifiers may be inferred. Body: 10003469-100034cd
 * Decompiler message: 
 */

DWORD __cdecl FUN_10003469(uint param_1,LONG param_2,DWORD param_3)

{
  DWORD DVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_10009540) &&
     ((*(byte *)((&DAT_10009440)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_10004a34(param_1);
    DVar1 = FUN_100034ce(param_1,param_2,param_3);
    FUN_10004a93(param_1);
    return DVar1;
  }
  pDVar2 = FUN_10004961();
  *pDVar2 = 9;
  pDVar2 = FUN_1000496a();
  *pDVar2 = 0;
  return 0xffffffff;
}

