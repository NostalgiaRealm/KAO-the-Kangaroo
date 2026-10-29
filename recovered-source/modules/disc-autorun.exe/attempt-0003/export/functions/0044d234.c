/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044d234 reviewed_launcher_0044d234
 * Signature and identifiers may be inferred. Body: 0044d234-0044d26b
 * Decompiler message: 
 */

void reviewed_launcher_0044d234(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  *(undefined1 *)(piVar1 + 0xe) = 0;
  FUN_0044d2e0((int)piVar1);
  FUN_00441d50((HWND)piVar1[10]);
  FUN_00414320(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

