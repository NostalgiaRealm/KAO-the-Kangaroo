/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bed09 FUN_004bed09
 * Signature and identifiers may be inferred. Body: 004bed09-004bed31
 * Decompiler message: 
 */

void FUN_004bed09(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_00647fe0;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  DAT_00647e4c = 0;
  DAT_00647edc = 0;
  DAT_006480e4 = 0;
  DAT_00647ed0 = 0;
  DAT_00647ed4 = 0;
  DAT_00647ed8 = 0;
  return;
}

