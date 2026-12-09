/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10008ab5 FUN_10008ab5
 * Signature and identifiers may be inferred. Body: 10008ab5-10008bf6
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10008ab5(int param_1)

{
  BOOL BVar1;
  undefined4 uVar2;
  int iVar3;
  
  FUN_10003483((uint *)s__NTRd_10016408);
  _memset(DAT_10017cb8,0xcc,DAT_10017e14);
  _memset(DAT_10017f18,0xcc,DAT_10017e14);
  SetFilePointer(DAT_10017ca8,param_1 * DAT_10017e14,(PLONG)0x0,0);
  BVar1 = ReadFile(DAT_10017ca8,DAT_10017cb8,DAT_10017e14,(LPDWORD)&DAT_10017cd4,(LPOVERLAPPED)0x0);
  if (BVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar3 = FUN_1000bb50(DAT_10017cb8,DAT_10017f18,DAT_10017e14);
    if (iVar3 == 0) {
      uVar2 = 0;
    }
    else {
      SetFilePointer(DAT_10017ca8,param_1 * DAT_10017e14,(PLONG)0x0,0);
      BVar1 = ReadFile(DAT_10017ca8,DAT_10017f18,DAT_10017e14,(LPDWORD)&DAT_10017cd4,
                       (LPOVERLAPPED)0x0);
      if (BVar1 == 0) {
        uVar2 = 0;
      }
      else {
        iVar3 = FUN_1000bb50(DAT_10017cb8,DAT_10017f18,DAT_10017e14);
        if (iVar3 == 0) {
          uVar2 = 1;
        }
        else {
          uVar2 = 0;
        }
      }
    }
  }
  return uVar2;
}

