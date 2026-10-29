/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455484 reviewed_launcher_00455484
 * Signature and identifiers may be inferred. Body: 00455484-004554a7
 * Decompiler message: 
 */

void reviewed_launcher_00455484(int *param_1,UINT *param_2)

{
  HWND hWnd;
  UINT UVar1;
  UINT Msg;
  UINT wParam;
  
  UVar1 = param_2[2];
  wParam = param_2[1];
  Msg = *param_2;
  hWnd = (HWND)FUN_00432394(param_1);
  UVar1 = DefWindowProcA(hWnd,Msg,wParam,UVar1);
  param_2[3] = UVar1;
  return;
}

