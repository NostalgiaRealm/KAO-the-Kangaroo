/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b8577 FUN_004b8577
 * Signature and identifiers may be inferred. Body: 004b8577-004b85ae
 * Decompiler message: 
 */

void FUN_004b8577(char *param_1,int param_2,undefined4 param_3,int *param_4)

{
  char cVar1;
  
  do {
    if (param_2 < 1) {
      return;
    }
    param_2 = param_2 + -1;
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    FUN_004b8511((int)cVar1,param_3,param_4);
  } while (*param_4 != -1);
  return;
}

