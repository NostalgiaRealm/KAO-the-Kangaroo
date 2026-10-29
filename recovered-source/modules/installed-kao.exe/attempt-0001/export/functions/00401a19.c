/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401a19 thunk_FUN_004995c0
 * Signature and identifiers may be inferred. Body: 00401a19-00401a1d
 * Decompiler message: 
 */

void thunk_FUN_004995c0(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (DAT_005ccd38 != (code *)0x0) {
    (*DAT_005ccd38)();
  }
  puVar2 = &DAT_005ccd28;
  for (iVar1 = 0x2b; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  DAT_005ccdd4 = 0;
  if (DAT_005ccdd8 != 0) {
    iVar1 = CallDLL(DAT_005ccdd8);
    if (iVar1 == 0) {
      thunk_FUN_0042ec60(s_Unable_to_free_dynamic_link_libr_004deacc);
      DAT_005ccdd8 = 0;
    }
  }
  return;
}

