/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00441c9c FUN_00441c9c
 * Signature and identifiers may be inferred. Body: 00441c9c-00441d48
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

HWND FUN_00441c9c(void)

{
  BOOL BVar1;
  HWND hWnd;
  undefined1 *dwNewLong;
  undefined4 in_stack_00000004;
  tagWNDCLASSA local_2c;
  
  _DAT_0047b94c = DAT_0047d4d8;
  BVar1 = GetClassInfoA(DAT_0047d4d8,PTR_s_TPUtilWindow_0047b960,&local_2c);
  if ((BVar1 == 0) || (local_2c.lpfnWndProc != DefWindowProcA)) {
    if (BVar1 != 0) {
      UnregisterClassA(PTR_s_TPUtilWindow_0047b960,DAT_0047d4d8);
    }
    RegisterClassA((WNDCLASSA *)&DAT_0047b93c);
  }
  hWnd = CreateWindowExA(0x80,PTR_s_TPUtilWindow_0047b960,"",0x80000000,0,0,0,0,(HWND)0x0,(HMENU)0x0
                         ,DAT_0047d4d8,(LPVOID)0x0);
  if (in_stack_00000004._2_2_ != 0) {
    dwNewLong = FUN_00441be0();
    SetWindowLongA(hWnd,-4,(LONG)dwNewLong);
  }
  return hWnd;
}

