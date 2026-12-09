/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004119f8 reviewed_launcher_004119f8
 * Signature and identifiers may be inferred. Body: 004119f8-00411a2d
 * Decompiler message: 
 */

void reviewed_launcher_004119f8(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_00406d98();
  FreeResource((HGLOBAL)piVar1[5]);
  FUN_00402e34(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

