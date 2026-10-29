/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004aec70 FUN_004aec70
 * Signature and identifiers may be inferred. Body: 004aec70-004aec8a
 * Decompiler message: 
 */

int FUN_004aec70(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  for (; param_2 != 0; param_2 = param_2 + -1) {
    iVar1 = *param_1;
    param_1 = param_1 + 1;
    iVar2 = iVar2 + iVar1;
  }
  return iVar2;
}

