/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b1c02 FUN_004b1c02
 * Signature and identifiers may be inferred. Body: 004b1c02-004b1c08
 * Decompiler message: 
 */

void FUN_004b1c02(void)

{
  code *pcVar1;
  
  CallDLL();
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

