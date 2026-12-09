/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bd43c gap_routine_004bd43c
 * Signature and identifiers may be inferred. Body: 004bd43c-004bd465
 * Decompiler message: 
 */

void gap_routine_004bd43c(void)

{
  uint *puVar1;
  int iVar2;
  
  iVar2 = DAT_00647cc0;
  FUN_004b56e7();
  if ((iVar2 != 0) && (puVar1 = *(uint **)(iVar2 + 4), (*puVar1 & 0x10008) != 0)) {
    puVar1[8] = 0;
    puVar1[9] = 0xffff;
  }
  return;
}

