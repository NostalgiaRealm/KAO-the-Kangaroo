/* Module: nomouse-relocated-cs1000; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 1000:13f1 FUN_1000_13f1
 * Signature and identifiers may be inferred. Body: 1000:13f1-1000:1401
 * Decompiler message: 
 */

void __cdecl16near FUN_1000_13f1(void)

{
  code *pcVar1;
  byte bVar2;
  
  pcVar1 = (code *)swi(0x10);
  bVar2 = (*pcVar1)();
  if (bVar2 < 4) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
  }
  return;
}

