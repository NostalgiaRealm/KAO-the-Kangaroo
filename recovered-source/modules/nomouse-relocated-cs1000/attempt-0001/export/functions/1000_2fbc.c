/* Module: nomouse-relocated-cs1000; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 1000:2fbc FUN_1000_2fbc
 * Signature and identifiers may be inferred. Body: 1000:2fbc-1000:2fe1
 * Decompiler message: 
 */

void __cdecl16near FUN_1000_2fbc(void)

{
  code *pcVar1;
  byte bVar2;
  char cVar3;
  
  cVar3 = '\0';
  pcVar1 = (code *)swi(0x2f);
  (*pcVar1)();
  if (cVar3 != '\0') {
    DAT_1000_2f81 = 1;
    pcVar1 = (code *)swi(0x21);
    bVar2 = (*pcVar1)();
    if (6 < bVar2) {
      DAT_1000_2f82 = 1;
    }
  }
  return;
}

