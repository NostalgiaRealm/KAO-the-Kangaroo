/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10003541 FUN_10003541
 * Signature and identifiers may be inferred. Body: 10003541-100035a5
 * Decompiler message: 
 */

int __cdecl FUN_10003541(uint param_1,char *param_2,uint param_3)

{
  int iVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_10009540) &&
     ((*(byte *)((&DAT_10009440)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_10004a34(param_1);
    iVar1 = FUN_100035a6(param_1,param_2,param_3);
    FUN_10004a93(param_1);
    return iVar1;
  }
  pDVar2 = FUN_10004961();
  *pDVar2 = 9;
  pDVar2 = FUN_1000496a();
  *pDVar2 = 0;
  return -1;
}

