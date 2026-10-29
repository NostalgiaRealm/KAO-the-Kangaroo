/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044d754 reviewed_launcher_0044d754
 * Signature and identifiers may be inferred. Body: 0044d754-0044d79f
 * Decompiler message: 
 */

void reviewed_launcher_0044d754(int *param_1,char param_2)

{
  int *piVar1;
  int *piVar2;
  byte extraout_DL;
  
  piVar2 = FUN_004031a4(param_1,param_2);
  FUN_0044d9e8(piVar2,0);
  piVar1 = (int *)piVar2[0x7f];
  piVar1[8] = 0;
  piVar1[9] = 0;
  FUN_00402e44(piVar1);
  FUN_00402e44((int *)piVar2[0x7e]);
  FUN_00433d98(piVar2,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar2);
  }
  return;
}

