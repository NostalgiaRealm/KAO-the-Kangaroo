/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00424e98 reviewed_launcher_00424e98
 * Signature and identifiers may be inferred. Body: 00424e98-00424ed2
 * Decompiler message: 
 */

void reviewed_launcher_00424e98(int *param_1,undefined4 param_2,undefined4 param_3)

{
  HWND hWnd;
  uint uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int nIndex;
  
  if (((char)param_1[0x7e] != '\0') && ((*(byte *)(param_1 + 0x11) & 1) == 0)) {
    nIndex = -0x10;
    hWnd = (HWND)FUN_00432394(param_1);
    uVar1 = GetWindowLongA(hWnd,nIndex);
    param_3 = extraout_ECX;
    if ((uVar1 & 4) == 0) {
      FUN_0042495c(param_1);
      param_3 = extraout_ECX_00;
    }
  }
  FUN_004317f0(param_1,param_2,param_3);
  return;
}

