/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041788c FUN_0041788c
 * Signature and identifiers may be inferred. Body: 0041788c-004178e6
 * Decompiler message: 
 */

void FUN_0041788c(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_0040fc34(DAT_0047d6a4,(int)piVar1);
  FUN_00417fa4(piVar1,0);
  FUN_00402e44((int *)piVar1[3]);
  FUN_00402e44((int *)piVar1[4]);
  FUN_00402e44((int *)piVar1[5]);
  DeleteCriticalSection((LPCRITICAL_SECTION)(piVar1 + 0xe));
  FUN_0040fe44(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

