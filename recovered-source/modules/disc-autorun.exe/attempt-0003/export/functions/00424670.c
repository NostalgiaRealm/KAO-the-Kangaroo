/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00424670 reviewed_launcher_00424670
 * Signature and identifiers may be inferred. Body: 00424670-0042468d
 * Decompiler message: 
 */

void reviewed_launcher_00424670(int *param_1,WPARAM param_2)

{
  HWND hWnd;
  UINT Msg;
  LPARAM lParam;
  
  lParam = 0;
  Msg = 0xc5;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,param_2,lParam);
  return;
}

