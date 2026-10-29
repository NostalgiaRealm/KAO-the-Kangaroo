/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040245f thunk_FUN_0043e570
 * Signature and identifiers may be inferred. Body: 0040245f-00402463
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043e570(int param_1)

{
  if (*(char *)(DAT_0063575c + 0x49 + param_1 * 0x4c) != '\0') {
    *(undefined1 *)(DAT_0063575c + param_1 * 0x4c + 0x49) = 0;
    return 1;
  }
  return 0;
}

