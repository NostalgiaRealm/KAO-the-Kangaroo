/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000dbf0 __chsize
 * Signature and identifiers may be inferred. Body: 1000dbf0-1000dd56
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __chsize
   
   Library: Visual Studio 1998 Release */

int __cdecl __chsize(int _FileHandle,long _Size)

{
  DWORD DVar1;
  DWORD DVar2;
  uint uVar3;
  int iVar4;
  HANDLE hFile;
  BOOL BVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  undefined4 *puVar9;
  uint in_stack_00001008;
  int in_stack_0000100c;
  
  FUN_1000ec40();
  iVar7 = 0;
  if ((DAT_1001cf10 <= in_stack_00001008) ||
     ((*(byte *)(*(int *)((int)&DAT_1001cf20 + ((int)(in_stack_00001008 & 0xffffffe7) >> 3)) + 4 +
                (in_stack_00001008 & 0x1f) * 8) & 1) == 0)) {
    _DAT_10016b60 = 9;
    return -1;
  }
  DVar1 = FUN_1000b4b0(in_stack_00001008,0,1);
  if ((DVar1 == 0xffffffff) || (DVar2 = FUN_1000b4b0(in_stack_00001008,0,2), DVar2 == 0xffffffff)) {
    return -1;
  }
  uVar8 = in_stack_0000100c - DVar2;
  if ((int)uVar8 < 1) {
    if ((int)uVar8 < 0) {
      FUN_1000b4b0(in_stack_00001008,in_stack_0000100c,0);
      hFile = (HANDLE)FUN_1000dba0(in_stack_00001008);
      BVar5 = SetEndOfFile(hFile);
      iVar7 = -(uint)(BVar5 == 0);
      if (iVar7 == -1) {
        _DAT_10016b60 = 0xd;
        DAT_10016b64 = GetLastError();
      }
    }
  }
  else {
    puVar9 = (undefined4 *)register0x00000010;
    for (iVar6 = 0x400; puVar9 = puVar9 + 1, iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar9 = 0;
    }
    iVar6 = FUN_1000ebc0(in_stack_00001008,0x8000);
    do {
      uVar3 = 0x1000;
      if ((int)uVar8 < 0x1000) {
        uVar3 = uVar8;
      }
      iVar4 = FUN_1000b280(in_stack_00001008,(char *)&_FileHandle,uVar3);
      if (iVar4 == -1) {
        if (DAT_10016b64 == 5) {
          _DAT_10016b60 = 0xd;
        }
        iVar7 = -1;
        break;
      }
      uVar8 = uVar8 - iVar4;
    } while (0 < (int)uVar8);
    FUN_1000ebc0(in_stack_00001008,iVar6);
  }
  FUN_1000b4b0(in_stack_00001008,DVar1,0);
  return iVar7;
}

