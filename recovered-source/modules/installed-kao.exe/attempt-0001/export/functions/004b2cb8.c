/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b2cb8 FUN_004b2cb8
 * Signature and identifiers may be inferred. Body: 004b2cb8-004b2cbe
 * Decompiler message: 
 */

void FUN_004b2cb8(void)

{
  code *pcVar1;
  
  CallDLL();
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

