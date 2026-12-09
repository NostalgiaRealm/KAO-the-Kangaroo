/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b01c FUN_0042b01c
 * Signature and identifiers may be inferred. Body: 0042b01c-0042b04d
 * Decompiler message: 
 */

void FUN_0042b01c(int *param_1)

{
  if (param_1[0x17] != 0) {
    FUN_00417fa4(param_1,0);
    FUN_0040fc34(DAT_0047d788,(int)param_1);
    ReleaseDC((HWND)param_1[0x18],(HDC)param_1[0x17]);
    param_1[0x17] = 0;
  }
  return;
}

