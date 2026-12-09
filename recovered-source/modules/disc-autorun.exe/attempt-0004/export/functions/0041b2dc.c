/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041b2dc reviewed_launcher_0041b2dc
 * Signature and identifiers may be inferred. Body: 0041b2dc-0041b307
 * Decompiler message: 
 */

void reviewed_launcher_0041b2dc(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_0041b308(piVar1);
  FUN_0041788c(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

