/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004589a0 FUN_004589a0
 * Signature and identifiers may be inferred. Body: 004589a0-004589cf
 * Decompiler message: 
 */

void FUN_004589a0(int *param_1,char param_2)

{
  uint wParam;
  HWND hWnd;
  UINT Msg;
  LPARAM lParam;
  
  if (param_2 != (char)param_1[0x90]) {
    *(char *)(param_1 + 0x90) = param_2;
    lParam = 1;
    wParam = (uint)*(byte *)(param_1 + 0x90);
    Msg = 0x43f;
    hWnd = (HWND)FUN_00432394(param_1);
    SendMessageA(hWnd,Msg,wParam,lParam);
  }
  return;
}

