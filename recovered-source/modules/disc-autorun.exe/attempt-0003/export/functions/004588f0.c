/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004588f0 reviewed_launcher_004588f0
 * Signature and identifiers may be inferred. Body: 004588f0-00458930
 * Decompiler message: 
 */

void reviewed_launcher_004588f0(int *param_1,int *param_2)

{
  int iVar1;
  undefined *lParam;
  HWND hWnd;
  uint uVar2;
  UINT Msg;
  WPARAM wParam;
  
  iVar1 = (**(code **)(*param_1 + 0xb8))();
  FUN_0040409c(param_2,iVar1 + 1);
  lParam = FUN_00403f2c((undefined *)*param_2);
  wParam = 0;
  Msg = 0x43e;
  hWnd = (HWND)FUN_00432394(param_1);
  uVar2 = SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  FUN_0040409c(param_2,uVar2);
  return;
}

