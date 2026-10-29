/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00436f14 FUN_00436f14
 * Signature and identifiers may be inferred. Body: 00436f14-00436f46
 * Decompiler message: 
 */

void FUN_00436f14(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  if (piVar1[0x13] != 0) {
    FUN_00437308(piVar1[0x13],(int)piVar1);
  }
  FUN_00414bdc(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

