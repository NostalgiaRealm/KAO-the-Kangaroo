/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004017c1 reviewed_ilt_target_004ae7c0
 * Signature and identifiers may be inferred. Body: 004017c1-004017c5
 * Decompiler message: 
 */

void reviewed_ilt_target_004ae7c0(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  if (0 < DAT_006473c0) {
    puVar1 = &DAT_00645264;
    iVar2 = DAT_006473c0;
    do {
      *puVar1 = 1;
      puVar1 = puVar1 + 0x44;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    DAT_006473d0 = 1;
    return;
  }
  DAT_006473d0 = 1;
  return;
}

