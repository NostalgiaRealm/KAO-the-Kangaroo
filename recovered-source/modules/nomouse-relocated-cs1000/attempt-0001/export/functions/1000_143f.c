/* Module: nomouse-relocated-cs1000; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 1000:143f FUN_1000_143f
 * Signature and identifiers may be inferred. Body: 1000:143f-1000:1461
 * Decompiler message: 
 */

void __cdecl16near FUN_1000_143f(void)

{
  code *pcVar1;
  char cVar2;
  int iVar3;
  undefined2 unaff_DS;
  bool bVar4;
  
  pcVar1 = (code *)swi(0x21);
  cVar2 = (*pcVar1)();
  if (cVar2 == *(char *)0x1f6) {
    iVar3 = 10;
    do {
      bVar4 = false;
      pcVar1 = (code *)swi(0x21);
      (*pcVar1)();
      if (!bVar4) {
        return;
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    *(undefined2 *)0x1480 = 0xffff;
  }
  return;
}

