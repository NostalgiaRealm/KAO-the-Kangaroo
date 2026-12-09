/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00414af8 reviewed_launcher_00414af8
 * Signature and identifiers may be inferred. Body: 00414af8-00414b2a
 * Decompiler message: 
 */

void reviewed_launcher_00414af8(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  if (piVar1[4] != 0) {
    FUN_00414ce0(piVar1[4],(int)piVar1);
  }
  FUN_00402e34(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

