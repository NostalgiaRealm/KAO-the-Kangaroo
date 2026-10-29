/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00448dd0 FUN_00448dd0
 * Signature and identifiers may be inferred. Body: 00448dd0-00448e42
 * Decompiler message: 
 */

void FUN_00448dd0(undefined4 param_1,undefined4 param_2,DWORD param_3)

{
  DWORD dwThreadId;
  DWORD DStack_4;
  
  if (*(char *)(DAT_0047d7d0 + 0x95) == '\0') {
    DStack_4 = param_3;
    if (DAT_0047d7ec == (HHOOK)0x0) {
      dwThreadId = GetCurrentThreadId();
      DAT_0047d7ec = SetWindowsHookExA(3,FUN_00448d8c,(HINSTANCE)0x0,dwThreadId);
    }
    if (DAT_0047d7e8 == (HANDLE)0x0) {
      DAT_0047d7e8 = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCSTR)0x0);
    }
    if (DAT_0047d7f0 == (HANDLE)0x0) {
      DAT_0047d7f0 = CreateThread((LPSECURITY_ATTRIBUTES)0x0,1000,
                                  (LPTHREAD_START_ROUTINE)&LAB_00448d30,(LPVOID)0x0,0,&DStack_4);
    }
  }
  return;
}

