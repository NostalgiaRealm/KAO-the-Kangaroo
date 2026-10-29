/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10005b81 FUN_10005b81
 * Signature and identifiers may be inferred. Body: 10005b81-10005be6
 * Decompiler message: 
 */

void FUN_10005b81(void)

{
  BOOL BVar1;
  tagMSG local_20;
  
  if (DAT_1001595c != 0) {
    SetWindowPos(DAT_10015938,(HWND)0xffffffff,0,0,0,0,3);
    BVar1 = PeekMessageA(&local_20,(HWND)0x0,0,0,1);
    if (BVar1 != 0) {
      TranslateMessage(&local_20);
      DispatchMessageA(&local_20);
    }
  }
  return;
}

