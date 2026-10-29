/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100050ed FUN_100050ed
 * Signature and identifiers may be inferred. Body: 100050ed-1000517f
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100050ed(uint param_1)

{
  HANDLE hFile;
  BOOL BVar1;
  DWORD DVar2;
  DWORD *pDVar3;
  int iVar4;
  undefined4 uVar5;
  
  if (DAT_10009540 <= param_1) {
LAB_1000516e:
    pDVar3 = FUN_10004961();
    *pDVar3 = 9;
    return 0xffffffff;
  }
  iVar4 = (param_1 & 0x1f) * 0x24;
  if ((*(byte *)((&DAT_10009440)[(int)param_1 >> 5] + 4 + iVar4) & 1) == 0) goto LAB_1000516e;
  FUN_10004a34(param_1);
  if ((*(byte *)((&DAT_10009440)[(int)param_1 >> 5] + 4 + iVar4) & 1) != 0) {
    hFile = (HANDLE)FUN_100049f2(param_1);
    BVar1 = FlushFileBuffers(hFile);
    if (BVar1 == 0) {
      DVar2 = GetLastError();
    }
    else {
      DVar2 = 0;
    }
    uVar5 = 0;
    if (DVar2 == 0) goto LAB_10005163;
    pDVar3 = FUN_1000496a();
    *pDVar3 = DVar2;
  }
  pDVar3 = FUN_10004961();
  *pDVar3 = 9;
  uVar5 = 0xffffffff;
LAB_10005163:
  FUN_10004a93(param_1);
  return uVar5;
}

