/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454a3c FUN_00454a3c
 * Signature and identifiers may be inferred. Body: 00454a3c-00454a8c
 * Decompiler message: 
 */

void FUN_00454a3c(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_0040c3b4(piVar1 + 0x7c);
  FUN_0040c3b4(piVar1 + 0x84);
  FUN_0040c3b4(piVar1 + 0x82);
  FUN_0040c3b4(piVar1 + 0x7e);
  FUN_0042e51c(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

