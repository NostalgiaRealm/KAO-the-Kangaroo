/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bec8c FUN_004bec8c
 * Signature and identifiers may be inferred. Body: 004bec8c-004becd5
 * Decompiler message: 
 */

int FUN_004bec8c(int param_1)

{
  DAT_00647e10 = 0;
  if (param_1 == -2) {
    DAT_00647e10 = 1;
    param_1 = CallDLL();
  }
  if (param_1 == -3) {
    DAT_00647e10 = 1;
    param_1 = CallDLL();
  }
  if (param_1 == -4) {
    DAT_00647e10 = 1;
    param_1 = DAT_00647cac;
  }
  return param_1;
}

