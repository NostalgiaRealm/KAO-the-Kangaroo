/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401e7e thunk_FUN_00429e40
 * Signature and identifiers may be inferred. Body: 00401e7e-00401e82
 * Decompiler message: 
 */

int thunk_FUN_00429e40(void)

{
  int iVar1;
  
  if (DAT_0055b1b4 == 0) {
    return -1;
  }
  iVar1 = thunk_FUN_0045c520();
  if (iVar1 != 0) {
    return (DAT_005247fc * 8 + -8) - DAT_00557d3c;
  }
  return (DAT_005247fc * 4 + -4) - DAT_00557d3c;
}

