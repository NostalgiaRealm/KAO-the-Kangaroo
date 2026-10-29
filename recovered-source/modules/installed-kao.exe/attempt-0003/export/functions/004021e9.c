/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004021e9 thunk_FUN_004a5600
 * Signature and identifiers may be inferred. Body: 004021e9-004021ed
 * Decompiler message: 
 */

undefined4 thunk_FUN_004a5600(int param_1)

{
  if (*(char *)((int)&DAT_0055a6b4 + (&DAT_00628be0)[param_1]) != '\0') {
    return 1;
  }
  switch(param_1) {
  case 0:
    if (DAT_0055a7cc < -2) {
      return 1;
    }
    break;
  case 1:
    if (2 < DAT_0055a7cc) {
      return 1;
    }
    break;
  case 2:
    if (DAT_0055a7c8 < -2) {
      return 1;
    }
    break;
  case 3:
    if (2 < DAT_0055a7c8) {
      return 1;
    }
  }
  return 0;
}

