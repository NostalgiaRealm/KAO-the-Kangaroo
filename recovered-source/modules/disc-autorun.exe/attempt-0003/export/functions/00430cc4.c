/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00430cc4 reviewed_launcher_00430cc4
 * Signature and identifiers may be inferred. Body: 00430cc4-00430d1e
 * Decompiler message: 
 */

void reviewed_launcher_00430cc4
               (int *param_1,undefined4 param_2,LPRECT param_3,undefined4 param_4,
               undefined4 *param_5)

{
  HWND hWnd;
  LPRECT lpRect;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  uStack_c = *param_5;
  uStack_8 = param_5[1];
  lpRect = param_3;
  hWnd = (HWND)FUN_00432394(param_1);
  GetWindowRect(hWnd,lpRect);
  InflateRect(param_3,10,10);
  if (*(short *)((int)param_1 + 0x1aa) != 0) {
    (*(code *)param_1[0x6a])(param_1[0x6b],param_1,param_2,param_4,&uStack_c,param_3);
  }
  return;
}

