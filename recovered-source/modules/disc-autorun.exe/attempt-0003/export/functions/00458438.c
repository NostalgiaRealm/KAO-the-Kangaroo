/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458438 reviewed_launcher_00458438
 * Signature and identifiers may be inferred. Body: 00458438-00458493
 * Decompiler message: 
 */

void reviewed_launcher_00458438(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_00402e44((int *)piVar1[0x87]);
  FUN_00402e44((int *)piVar1[0x88]);
  FUN_00402e44((int *)piVar1[0x89]);
  FUN_00402e44((int *)piVar1[0x8c]);
  FUN_00402e44((int *)piVar1[0x8d]);
  FUN_00425390(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

