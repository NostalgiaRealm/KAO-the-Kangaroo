/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:331e FUN_0000_331e
 * Signature and identifiers may be inferred. Body: 0000:331e-0000:3344
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_331e(void)

{
  code *pcVar1;
  int in_CX;
  undefined2 unaff_DS;
  
  if (in_CX != 0) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    *(undefined1 *)0xc6 = 1;
  }
  return;
}

