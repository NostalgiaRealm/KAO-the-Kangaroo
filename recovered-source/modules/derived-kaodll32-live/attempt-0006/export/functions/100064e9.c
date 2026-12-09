/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100064e9 FUN_100064e9
 * Signature and identifiers may be inferred. Body: 100064e9-10006550
 * Decompiler message: 
 */

void FUN_100064e9(void)

{
  BOOL BVar1;
  tagMSG local_20;
  
  BVar1 = PeekMessageA(&local_20,(HWND)0x0,0,0,0);
  if (BVar1 != 0) {
    FUN_10003483((uint *)s__DovIN_10016050);
    BVar1 = GetMessageA(&local_20,(HWND)0x0,0,0);
    if (BVar1 != 0) {
      TranslateMessage(&local_20);
      DispatchMessageA(&local_20);
    }
    FUN_10003483((uint *)s__DovOUT_10016058);
  }
  return;
}

