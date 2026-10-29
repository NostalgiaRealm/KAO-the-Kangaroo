/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000ccc0 __mbctoupper
 * Signature and identifiers may be inferred. Body: 1000ccc0-1000cd4c
 * Decompiler message: 
 */

/* Library Function - Single Match
    __mbctoupper
   
   Library: Visual Studio 1998 Release */

uint __cdecl __mbctoupper(uint _Ch)

{
  int iVar1;
  byte bVar2;
  int unaff_EBX;
  undefined2 in_stack_fffffff8;
  byte local_4;
  byte local_3;
  
  if (_Ch < 0x100) {
    if ((0x60 < (int)_Ch) && ((int)_Ch < 0x7b)) {
      return _Ch - 0x20;
    }
    return _Ch;
  }
  bVar2 = (byte)(_Ch >> 8);
  if ((*(byte *)((int)&DAT_10016d20 + bVar2 + 1) & 4) == 0) {
    return _Ch;
  }
  iVar1 = ___crtLCMapStringA(DAT_10016e28,(LPCWSTR)0x200,(DWORD)&stack0xfffffffa,(LPCSTR)0x2,
                             (int)&local_4,(LPSTR)0x2,DAT_10016e24,unaff_EBX,
                             CONCAT13((char)_Ch,CONCAT12(bVar2,in_stack_fffffff8)));
  if (iVar1 == 0) {
    return _Ch;
  }
  return (uint)local_4 * 0x100 + (uint)local_3;
}

