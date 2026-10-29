/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00450100 FUN_00450100
 * Signature and identifiers may be inferred. Body: 00450100-00450136
 * Decompiler message: 
 */

int FUN_00450100(int *param_1,uint param_2,int param_3,int param_4)

{
  uint uVar1;
  
  if (param_2 == 0) {
    return -1;
  }
  uVar1 = 0;
  if (param_2 != 0) {
    do {
      if (param_4 < *param_1) {
        return uVar1 - 1;
      }
      param_1 = (int *)((int)param_1 + param_3);
      uVar1 = uVar1 + 1;
    } while (uVar1 < param_2);
  }
  return param_2 - 1;
}

