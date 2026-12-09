/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004248dc reviewed_launcher_004248dc
 * Signature and identifiers may be inferred. Body: 004248dc-0042493e
 * Decompiler message: 
 */

void reviewed_launcher_004248dc(int *param_1,int param_2)

{
  HWND pHVar1;
  UINT UVar2;
  WPARAM *wParam;
  WPARAM wParam_00;
  int *lParam;
  LPARAM lParam_00;
  WPARAM WStack_10;
  int iStack_c;
  
  wParam = &WStack_10;
  lParam = &iStack_c;
  UVar2 = 0xb0;
  pHVar1 = (HWND)FUN_00432394(param_1);
  SendMessageA(pHVar1,UVar2,(WPARAM)wParam,(LPARAM)lParam);
  param_2 = param_2 + WStack_10;
  UVar2 = 0xb1;
  iStack_c = param_2;
  pHVar1 = (HWND)FUN_00432394(param_1);
  SendMessageA(pHVar1,UVar2,WStack_10,param_2);
  lParam_00 = 0;
  wParam_00 = 0;
  UVar2 = 0xb7;
  pHVar1 = (HWND)FUN_00432394(param_1);
  SendMessageA(pHVar1,UVar2,wParam_00,lParam_00);
  return;
}

