/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425e0c reviewed_launcher_00425e0c
 * Signature and identifiers may be inferred. Body: 00425e0c-00425e2e
 * Decompiler message: 
 */

void reviewed_launcher_00425e0c(int *param_1)

{
  HWND hWnd;
  LPCSTR lpString;
  
  (**(code **)(*param_1 + -0x10))();
  if (param_1[0x15] != 0) {
    lpString = (LPCSTR)param_1[0x15];
    hWnd = (HWND)FUN_00432394(param_1);
    SetWindowTextA(hWnd,lpString);
  }
  return;
}

