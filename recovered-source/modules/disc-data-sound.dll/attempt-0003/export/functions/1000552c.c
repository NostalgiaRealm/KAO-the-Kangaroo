/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 1000552c FUN_1000552c
 * Signature and identifiers may be inferred. Body: 1000552c-100055ae
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000552c(uint param_1)

{
  int iVar1;
  int iVar2;
  HANDLE hObject;
  BOOL BVar3;
  DWORD DVar4;
  undefined4 uVar5;
  
  iVar1 = FUN_100049f2(param_1);
  if (iVar1 != -1) {
    if ((param_1 == 1) || (param_1 == 2)) {
      iVar1 = FUN_100049f2(2);
      iVar2 = FUN_100049f2(1);
      if (iVar2 == iVar1) goto LAB_1000557a;
    }
    hObject = (HANDLE)FUN_100049f2(param_1);
    BVar3 = CloseHandle(hObject);
    if (BVar3 == 0) {
      DVar4 = GetLastError();
      goto LAB_1000557c;
    }
  }
LAB_1000557a:
  DVar4 = 0;
LAB_1000557c:
  FUN_10004973(param_1);
  *(undefined1 *)((&DAT_10009440)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) = 0;
  if (DVar4 == 0) {
    uVar5 = 0;
  }
  else {
    FUN_100048ee(DVar4);
    uVar5 = 0xffffffff;
  }
  return uVar5;
}

