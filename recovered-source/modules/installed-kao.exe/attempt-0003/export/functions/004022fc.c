/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004022fc thunk_FUN_0040ee30
 * Signature and identifiers may be inferred. Body: 004022fc-00402300
 * Decompiler message: 
 */

undefined4 thunk_FUN_0040ee30(int param_1)

{
  char cVar1;
  
  cVar1 = *(char *)(param_1 * 0x2e0 + 0x5139c0);
  if ((cVar1 != '\x06') && (cVar1 != -1)) {
    return 0;
  }
  return 1;
}

