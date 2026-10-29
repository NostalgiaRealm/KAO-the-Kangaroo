/* Module: nomouse-relocated-cs1000; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 1000:2ed2 FUN_1000_2ed2
 * Signature and identifiers may be inferred. Body: 1000:2ed2-1000:2ef6
 * Decompiler message: 
 */

void __cdecl16near FUN_1000_2ed2(void)

{
  code *pcVar1;
  undefined1 in_CF;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  if (!(bool)in_CF) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    DAT_1000_2ed1 = 1;
    return;
  }
  DAT_1000_2ed1 = 0;
  return;
}

