/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043348c FUN_0043348c
 * Signature and identifiers may be inferred. Body: 0043348c-004334ca
 * Decompiler message: 
 */

void FUN_0043348c(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  if (piVar1 == DAT_0047b7a4) {
    FUN_00429784((int *)0x0);
  }
  FUN_00402e44((int *)piVar1[0x48]);
  FUN_0042b590(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

