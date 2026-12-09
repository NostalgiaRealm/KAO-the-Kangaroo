/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040fe44 FUN_0040fe44
 * Signature and identifiers may be inferred. Body: 0040fe44-0040fe6f
 * Decompiler message: 
 */

void FUN_0040fe44(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_00411f80((int)piVar1);
  FUN_00402e34(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

