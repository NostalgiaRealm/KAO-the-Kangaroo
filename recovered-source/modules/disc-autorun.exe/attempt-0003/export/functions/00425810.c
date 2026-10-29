/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425810 reviewed_launcher_00425810
 * Signature and identifiers may be inferred. Body: 00425810-0042582e
 * Decompiler message: 
 */

void reviewed_launcher_00425810(int param_1,WPARAM param_2)

{
  HWND hWnd;
  UINT Msg;
  LPARAM lParam;
  
  lParam = 0;
  Msg = 0x144;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  SendMessageA(hWnd,Msg,param_2,lParam);
  return;
}

