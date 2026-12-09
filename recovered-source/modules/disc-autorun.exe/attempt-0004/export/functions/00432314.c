/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00432314 reviewed_launcher_00432314
 * Signature and identifiers may be inferred. Body: 00432314-0043234b
 * Decompiler message: 
 */

void reviewed_launcher_00432314(int *param_1)

{
  int *piVar1;
  HWND hWnd;
  undefined4 extraout_ECX;
  
  piVar1 = FUN_00441ec4(param_1);
  if (piVar1 != (int *)0x0) {
    FUN_004459bc(piVar1,param_1,extraout_ECX);
    return;
  }
  if (param_1[0x59] == 0) {
    FUN_00441eec(param_1);
  }
  else {
    hWnd = (HWND)FUN_00432394(param_1);
    SetFocus(hWnd);
  }
  return;
}

