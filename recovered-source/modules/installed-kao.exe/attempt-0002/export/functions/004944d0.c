/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004944d0 reviewed_ilt_target_004944d0
 * Signature and identifiers may be inferred. Body: 004944d0-004944e8
 * Decompiler message: 
 */

int reviewed_ilt_target_004944d0(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    return 0;
  }
  iVar1 = FUN_004b5335();
  return iVar1 % param_1;
}

