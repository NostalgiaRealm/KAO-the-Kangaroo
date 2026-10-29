/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004415a0 reviewed_ilt_target_004415a0
 * Signature and identifiers may be inferred. Body: 004415a0-004415ee
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_004415a0(char param_1)

{
  int iVar1;
  
  iVar1 = FUN_004b32c2((int)param_1);
  if ((iVar1 != 0) || (param_1 == '_')) {
    return 0;
  }
  iVar1 = FUN_004b3340((int)param_1);
  if (iVar1 != 0) {
    return 1;
  }
  if ((param_1 != '#') && (param_1 != '\"')) {
    return 3;
  }
  return 2;
}

