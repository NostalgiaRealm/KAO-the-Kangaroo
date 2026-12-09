/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00424940 FUN_00424940
 * Signature and identifiers may be inferred. Body: 00424940-00424956
 * Decompiler message: 
 */

void FUN_00424940(int *param_1)

{
  HWND hWnd;
  LPCSTR lpString;
  
  lpString = "";
  hWnd = (HWND)FUN_00432394(param_1);
  SetWindowTextA(hWnd,lpString);
  return;
}

