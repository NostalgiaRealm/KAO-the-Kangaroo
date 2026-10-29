/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00445c74 FUN_00445c74
 * Signature and identifiers may be inferred. Body: 00445c74-00445cc0
 * Decompiler message: 
 */

void FUN_00445c74(int *param_1)

{
  HWND pHVar1;
  HWND pHVar2;
  
  if (((int *)param_1[0x82] != (int *)0x0) && (param_1[0x8e] == 0)) {
    param_1 = (int *)param_1[0x82];
  }
  pHVar1 = (HWND)FUN_00432394(param_1);
  SetFocus(pHVar1);
  pHVar1 = (HWND)FUN_00432394(param_1);
  pHVar2 = GetFocus();
  if (pHVar1 == pHVar2) {
    FUN_0042d260((int)param_1,0xb029,0,0);
  }
  return;
}

