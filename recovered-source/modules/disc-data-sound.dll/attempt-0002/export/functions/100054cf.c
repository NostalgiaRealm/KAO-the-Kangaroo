/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100054cf FUN_100054cf
 * Signature and identifiers may be inferred. Body: 100054cf-1000552b
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100054cf(uint param_1)

{
  undefined4 uVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_10009540) &&
     ((*(byte *)((&DAT_10009440)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_10004a34(param_1);
    uVar1 = FUN_1000552c(param_1);
    FUN_10004a93(param_1);
    return uVar1;
  }
  pDVar2 = FUN_10004961();
  *pDVar2 = 9;
  pDVar2 = FUN_1000496a();
  *pDVar2 = 0;
  return 0xffffffff;
}

