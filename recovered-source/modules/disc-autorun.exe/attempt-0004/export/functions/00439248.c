/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00439248 reviewed_launcher_00439248
 * Signature and identifiers may be inferred. Body: 00439248-0043927a
 * Decompiler message: 
 */

void reviewed_launcher_00439248(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  if (piVar1[1] != 0) {
    FUN_00438bd0(piVar1[1],(int)piVar1);
  }
  FUN_00402e34(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

