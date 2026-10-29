/* Module: nomouse-relocated-cs1000; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 1000:2fa8 FUN_1000_2fa8
 * Signature and identifiers may be inferred. Body: 1000:2fa7-1000:2fbb
 * Decompiler message: 
 */

void __cdecl16near FUN_1000_2fa8(void)

{
  code *pcVar1;
  
  if (DAT_1000_2f80 == '\x01') {
    pcVar1 = (code *)swi(0x2f);
    (*pcVar1)();
    DAT_1000_2f80 = 0;
    return;
  }
  return;
}

