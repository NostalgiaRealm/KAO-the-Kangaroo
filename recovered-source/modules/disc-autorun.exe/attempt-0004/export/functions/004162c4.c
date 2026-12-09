/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004162c4 reviewed_launcher_004162c4
 * Signature and identifiers may be inferred. Body: 004162c4-004162e5
 * Decompiler message: 
 */

void reviewed_launcher_004162c4(int *param_1,char param_2)

{
  int *piVar1;
  char extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  DeleteCriticalSection((LPCRITICAL_SECTION)(piVar1 + 2));
  if ('\0' < extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

