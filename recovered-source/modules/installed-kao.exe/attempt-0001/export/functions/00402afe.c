/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402afe thunk_FUN_0045a440
 * Signature and identifiers may be inferred. Body: 00402afe-00402b02
 * Decompiler message: 
 */

void thunk_FUN_0045a440(void)

{
  int iVar1;
  
  if ((DAT_005581dc == 2) && (DAT_005581e0 == 0x149)) {
    DAT_0055ac4c = 1;
    DAT_0055ac44 = DAT_0055ac40;
    iVar1 = thunk_FUN_004a4c90();
    DAT_0055ac50 = iVar1 + -0x1f;
    DAT_005581e8 = 0;
  }
  return;
}

