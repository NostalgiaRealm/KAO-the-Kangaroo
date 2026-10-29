/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004020e0 thunk_FUN_00407250
 * Signature and identifiers may be inferred. Body: 004020e0-004020e4
 * Decompiler message: 
 */

float10 thunk_FUN_00407250(float param_1,float param_2)

{
  if (ABS(param_1 - param_2) <= 360.0 - ABS(param_1 - param_2)) {
    if (param_2 < param_1) {
      return (float10)-1.0;
    }
    if (param_1 < param_2) {
      return (float10)1.0;
    }
  }
  else {
    if (param_2 < param_1) {
      return (float10)1.0;
    }
    if (param_1 < param_2) {
      return (float10)-1.0;
    }
  }
  return (float10)0.0;
}

