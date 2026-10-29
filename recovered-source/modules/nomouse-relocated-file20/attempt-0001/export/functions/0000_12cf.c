/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:12cf FUN_0000_12cf
 * Signature and identifiers may be inferred. Body: 0000:12cf-0000:12fa
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_12cf(void)

{
  code *pcVar1;
  undefined2 unaff_DS;
  bool bVar2;
  
  *(undefined1 *)0x1ee = 0;
  if (DAT_0000_2f82 != '\0') {
    bVar2 = 0xbe < *(byte *)0x1f6;
    *(char *)s_x__AUTORUN_INF_0000_12c0 = *(byte *)0x1f6 + 0x41;
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    if (!bVar2) {
      pcVar1 = (code *)swi(0x21);
      (*pcVar1)();
      *(undefined1 *)0x1ee = 1;
    }
  }
  return;
}

