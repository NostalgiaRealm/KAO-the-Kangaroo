/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:2ef7 FUN_0000_2ef7
 * Signature and identifiers may be inferred. Body: 0000:2ef7-0000:2f7f
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_2ef7(void)

{
  char *pcVar1;
  code *pcVar2;
  char *unaff_DI;
  undefined1 uVar3;
  
  if (DAT_0000_2ed1 != '\0') {
    uVar3 = unaff_DI < (char *)0x2ea1;
    if (unaff_DI == (char *)0x2ea1) {
      FUN_0000_2de5();
      FUN_0000_2df2();
      FUN_0000_2df2();
      FUN_0000_2df2();
      FUN_0000_2df2();
      uVar3 = 0;
      FUN_0000_2df2();
    }
    pcVar2 = (code *)swi(0x21);
    (*pcVar2)();
    if (!(bool)uVar3) {
      pcVar2 = (code *)swi(0x21);
      (*pcVar2)();
      do {
        pcVar1 = unaff_DI;
        unaff_DI = unaff_DI + 1;
      } while (*pcVar1 != '\0');
      pcVar2 = (code *)swi(0x21);
      (*pcVar2)();
      pcVar2 = (code *)swi(0x21);
      (*pcVar2)();
    }
  }
  return;
}

