/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00446358 reviewed_launcher_00446358
 * Signature and identifiers may be inferred. Body: 00446358-004463b7
 * Decompiler message: 
 */

void reviewed_launcher_00446358(int *param_1)

{
  HWND pHVar1;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  HMENU hMenu;
  
  if (*PTR_DAT_0047cbc0 != '\0') {
    lParam = 0;
    wParam = 1;
    Msg = 0x80;
    pHVar1 = (HWND)FUN_00432394(param_1);
    SendMessageA(pHVar1,Msg,wParam,lParam);
  }
  if ((param_1[0x8c] != 0) && (*(char *)((int)param_1 + 0x217) != '\x01')) {
    hMenu = (HMENU)0x0;
    pHVar1 = (HWND)FUN_00432394(param_1);
    SetMenu(pHVar1,hMenu);
    FUN_0043e294((int *)param_1[0x8c],0);
  }
  FUN_00431684(param_1);
  return;
}

