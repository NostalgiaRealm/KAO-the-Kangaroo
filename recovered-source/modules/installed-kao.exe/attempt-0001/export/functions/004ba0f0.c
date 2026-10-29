/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004ba0f0 FUN_004ba0f0
 * Signature and identifiers may be inferred. Body: 004ba0f0-004ba10a
 * Decompiler message: 
 */

undefined4 FUN_004ba0f0(undefined4 param_1)

{
  int iVar1;
  
  if (DAT_00647cb8 != (code *)0x0) {
    iVar1 = (*DAT_00647cb8)(param_1);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}

