/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041f414 reviewed_launcher_0041f414
 * Signature and identifiers may be inferred. Body: 0041f414-0041f48c
 * Decompiler message: 
 */

void reviewed_launcher_0041f414(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  if ((char)piVar1[7] != '\0') {
    FUN_0041f6b4((int)piVar1);
  }
  FUN_0041f490((int)piVar1,'\0');
  FUN_0041fe34((int)piVar1);
  FUN_0041fe70((int)piVar1);
  FUN_00402e44((int *)piVar1[1]);
  if ((HANDLE)piVar1[0xb] != (HANDLE)0x0) {
    ClosePrinter((HANDLE)piVar1[0xb]);
  }
  if ((HGLOBAL)piVar1[10] != (HGLOBAL)0x0) {
    GlobalUnlock((HGLOBAL)piVar1[10]);
    GlobalFree((HGLOBAL)piVar1[10]);
    piVar1[10] = 0;
  }
  FUN_00402e34(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

