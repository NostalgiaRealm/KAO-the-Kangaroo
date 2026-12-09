/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044614c reviewed_launcher_0044614c
 * Signature and identifiers may be inferred. Body: 0044614c-00446180
 * Decompiler message: 
 */

void reviewed_launcher_0044614c(int *param_1,undefined4 *param_2)

{
  HWND hWnd;
  BOOL BVar1;
  
  hWnd = (HWND)FUN_00432394(param_1);
  BVar1 = IsIconic(hWnd);
  if (BVar1 == 0) {
    reviewed_launcher_00430688(param_1,param_2);
    return;
  }
  *param_2 = 0x27;
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  return;
}

