/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437198 reviewed_launcher_00437198
 * Signature and identifiers may be inferred. Body: 00437198-004371e5
 * Decompiler message: 
 */

void reviewed_launcher_00437198(int *param_1,char param_2)

{
  int *piVar1;
  int *piVar2;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_00402e44((int *)piVar1[10]);
  while (0 < (int)((undefined4 *)piVar1[9])[2]) {
    piVar2 = (int *)FUN_0040f948((undefined4 *)piVar1[9]);
    FUN_00402e44(piVar2);
  }
  FUN_00402e44((int *)piVar1[9]);
  FUN_00414320(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

