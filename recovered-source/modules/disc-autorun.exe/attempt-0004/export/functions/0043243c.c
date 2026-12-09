/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043243c reviewed_launcher_0043243c
 * Signature and identifiers may be inferred. Body: 0043243c-0043245b
 * Decompiler message: 
 */

void reviewed_launcher_0043243c(int *param_1,LPPOINT param_2)

{
  HWND hWnd;
  
  param_2->x = 0;
  param_2->y = 0;
  hWnd = (HWND)FUN_00432394(param_1);
  ClientToScreen(hWnd,param_2);
  return;
}

