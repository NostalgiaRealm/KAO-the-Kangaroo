/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437534 reviewed_launcher_00437534
 * Signature and identifiers may be inferred. Body: 00437534-00437568
 * Decompiler message: 
 */

void reviewed_launcher_00437534(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_00402e44((int *)piVar1[0x1e]);
  FUN_00402e44((int *)piVar1[0x1f]);
  FUN_00436f14(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

