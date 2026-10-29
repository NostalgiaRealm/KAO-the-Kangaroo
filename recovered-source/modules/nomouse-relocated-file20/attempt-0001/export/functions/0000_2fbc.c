/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:2fbc FUN_0000_2fbc
 * Signature and identifiers may be inferred. Body: 0000:2fbc-0000:2fe1
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_2fbc(void)

{
  code *pcVar1;
  byte bVar2;
  char cVar3;
  
  cVar3 = '\0';
  pcVar1 = (code *)swi(0x2f);
  (*pcVar1)();
  if (cVar3 != '\0') {
    DAT_0000_2f81 = 1;
    pcVar1 = (code *)swi(0x21);
    bVar2 = (*pcVar1)();
    if (6 < bVar2) {
      DAT_0000_2f82 = 1;
    }
  }
  return;
}

