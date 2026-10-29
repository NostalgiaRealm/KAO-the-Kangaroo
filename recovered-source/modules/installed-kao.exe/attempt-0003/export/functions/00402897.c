/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402897 reviewed_ilt_target_004944d0
 * Signature and identifiers may be inferred. Body: 00402897-0040289b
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

