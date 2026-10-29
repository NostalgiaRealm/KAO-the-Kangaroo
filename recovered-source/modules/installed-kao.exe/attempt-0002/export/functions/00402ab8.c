/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402ab8 reviewed_ilt_target_004a6490
 * Signature and identifiers may be inferred. Body: 00402ab8-00402abc
 * Decompiler message: 
 */

int reviewed_ilt_target_004a6490(int param_1,int param_2,int *param_3)

{
  int iVar1;
  
  iVar1 = 0;
  if (-1 < param_2 + -4) {
    do {
      if (*(int *)(iVar1 + param_1) == *param_3) {
        return iVar1 + param_1;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 <= param_2 + -4);
  }
  return 0;
}

