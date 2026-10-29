/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004259f8 reviewed_launcher_004259f8
 * Signature and identifiers may be inferred. Body: 004259f8-00425a68
 * Decompiler message: 
 */

void reviewed_launcher_004259f8(int *param_1,char param_2)

{
  bool bVar1;
  int *piVar2;
  byte extraout_DL;
  
  piVar2 = FUN_004031a4(param_1,param_2);
  bVar1 = FUN_00432690((int)piVar2);
  if (bVar1) {
    (**(code **)(*piVar2 + 0x9c))();
  }
  FUN_00441c78(piVar2[0x85]);
  FUN_00441c78(piVar2[0x84]);
  FUN_00402e44((int *)piVar2[0x7d]);
  FUN_00402e44((int *)piVar2[0x7c]);
  FUN_00402e44((int *)piVar2[0x89]);
  FUN_0042e51c(piVar2,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar2);
  }
  return;
}

