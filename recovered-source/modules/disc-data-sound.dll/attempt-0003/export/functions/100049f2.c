/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100049f2 FUN_100049f2
 * Signature and identifiers may be inferred. Body: 100049f2-10004a33
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100049f2(uint param_1)

{
  DWORD *pDVar1;
  
  if ((param_1 < DAT_10009540) &&
     ((*(byte *)((&DAT_10009440)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    return *(undefined4 *)((&DAT_10009440)[(int)param_1 >> 5] + (param_1 & 0x1f) * 0x24);
  }
  pDVar1 = FUN_10004961();
  *pDVar1 = 9;
  pDVar1 = FUN_1000496a();
  *pDVar1 = 0;
  return 0xffffffff;
}

