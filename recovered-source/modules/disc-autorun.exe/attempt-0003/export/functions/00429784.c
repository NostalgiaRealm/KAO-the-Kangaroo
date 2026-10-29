/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00429784 FUN_00429784
 * Signature and identifiers may be inferred. Body: 00429784-004297c5
 * Decompiler message: 
 */

void FUN_00429784(int *param_1)

{
  undefined4 uVar1;
  HWND hWnd;
  int *piVar2;
  
  ReleaseCapture();
  DAT_0047b7a4 = (int *)0x0;
  if (param_1 != (int *)0x0) {
    uVar1 = FUN_00402fbc(param_1,(int)&LAB_00428794);
    piVar2 = param_1;
    if ((char)uVar1 == '\0') {
      if (param_1[9] == 0) {
        return;
      }
      piVar2 = (int *)param_1[9];
      DAT_0047b7a4 = param_1;
    }
    hWnd = (HWND)FUN_00432394(piVar2);
    SetCapture(hWnd);
  }
  return;
}

