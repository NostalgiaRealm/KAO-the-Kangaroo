/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00445e20 FUN_00445e20
 * Signature and identifiers may be inferred. Body: 00445e20-00445e68
 * Decompiler message: 
 */

void FUN_00445e20(UINT param_1,int *param_2,int *param_3)

{
  undefined4 uVar1;
  HWND hWnd;
  int *piVar2;
  WPARAM wParam;
  LPARAM lParam;
  
  if (param_2 != (int *)0x0) {
    do {
      piVar2 = param_2;
      param_2 = (int *)piVar2[9];
      if (param_2 == (int *)0x0) break;
      uVar1 = FUN_00402fbc(piVar2,(int)&PTR_reviewed_launcher_00432eb8_00440564);
    } while ((char)uVar1 == '\0');
    if ((piVar2 != (int *)0x0) && (param_3 != piVar2)) {
      lParam = 0;
      wParam = 0;
      hWnd = (HWND)FUN_00432394(piVar2);
      SendMessageA(hWnd,param_1,wParam,lParam);
    }
  }
  return;
}

