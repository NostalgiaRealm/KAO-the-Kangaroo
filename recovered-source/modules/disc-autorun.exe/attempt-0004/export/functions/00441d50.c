/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00441d50 FUN_00441d50
 * Signature and identifiers may be inferred. Body: 00441d50-00441d75
 * Decompiler message: 
 */

void FUN_00441d50(HWND param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)GetWindowLongA(param_1,-4);
  DestroyWindow(param_1);
  if (pcVar1 != DefWindowProcA) {
    FUN_00441c78((int)pcVar1);
  }
  return;
}

