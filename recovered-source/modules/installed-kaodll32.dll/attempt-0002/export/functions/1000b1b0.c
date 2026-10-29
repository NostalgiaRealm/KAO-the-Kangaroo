/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000b1b0 __close
 * Signature and identifiers may be inferred. Body: 1000b1b0-1000b276
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __close
   
   Library: Visual Studio 1998 Release */

int __cdecl __close(int _FileHandle)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  HANDLE hObject;
  BOOL BVar5;
  DWORD DVar6;
  
  if (DAT_1001cf10 <= (uint)_FileHandle) {
    _DAT_10016b60 = 9;
    DAT_10016b64 = 0;
    return -1;
  }
  piVar1 = (int *)((int)&DAT_1001cf20 + ((int)(_FileHandle & 0xffffffe7U) >> 3));
  iVar2 = (_FileHandle & 0x1fU) * 8;
  if ((*(byte *)(*piVar1 + 4 + iVar2) & 1) == 0) {
    _DAT_10016b60 = 9;
    DAT_10016b64 = 0;
    return -1;
  }
  if ((_FileHandle == 1) || (_FileHandle == 2)) {
    iVar3 = FUN_1000dba0(1);
    iVar4 = FUN_1000dba0(2);
    if (iVar3 != iVar4) goto LAB_1000b20b;
  }
  else {
LAB_1000b20b:
    hObject = (HANDLE)FUN_1000dba0(_FileHandle);
    BVar5 = CloseHandle(hObject);
    if (BVar5 == 0) {
      DVar6 = GetLastError();
      goto LAB_1000b22b;
    }
  }
  DVar6 = 0;
LAB_1000b22b:
  FUN_1000db10(_FileHandle);
  if (DVar6 == 0) {
    *(undefined1 *)(*piVar1 + 4 + iVar2) = 0;
    return 0;
  }
  FUN_1000cc50(DVar6);
  return -1;
}

