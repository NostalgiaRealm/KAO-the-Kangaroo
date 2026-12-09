/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045689c reviewed_launcher_0045689c
 * Signature and identifiers may be inferred. Body: 0045689c-004568d9
 * Decompiler message: 
 */

void reviewed_launcher_0045689c(int *param_1,int param_2)

{
  HWND hWnd;
  LRESULT LVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  lParam = 0;
  wParam = 0;
  Msg = 0x400;
  hWnd = (HWND)FUN_00432394(param_1);
  LVar1 = SendMessageA(hWnd,Msg,wParam,lParam);
  param_1[0x84] = LVar1;
  FUN_00403020(param_1,extraout_EDX,extraout_ECX);
  *(undefined4 *)(param_2 + 0xc) = 0;
  return;
}

