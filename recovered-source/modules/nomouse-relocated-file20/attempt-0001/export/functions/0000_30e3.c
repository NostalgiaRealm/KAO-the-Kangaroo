/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:30e3 FUN_0000_30e3
 * Signature and identifiers may be inferred. Body: 0000:30e3-0000:311d
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_30e3(void)

{
  char *pcVar1;
  char *pcVar2;
  code *pcVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  undefined2 unaff_DS;
  undefined1 uVar7;
  
  if (*(char *)0x5f == '\x01') {
    iVar4 = 5;
    uVar7 = 0;
    while( true ) {
      pcVar3 = (code *)swi(0x21);
      (*pcVar3)();
      if (!(bool)uVar7) break;
      iVar4 = iVar4 + -1;
      if (iVar4 == 0) {
        return;
      }
    }
    pcVar3 = (code *)swi(0x21);
    (*pcVar3)();
    pcVar5 = (char *)s_C__NOMOUSE_SP_0000_30d4;
    pcVar6 = (char *)s_NOMOUSE_SP_0000_0003;
    for (iVar4 = 0xe; iVar4 != 0; iVar4 = iVar4 + -1) {
      pcVar2 = pcVar6;
      pcVar6 = pcVar6 + 1;
      pcVar1 = pcVar5;
      pcVar5 = pcVar5 + 1;
      *pcVar2 = *pcVar1;
    }
    *(undefined1 *)0x30e2 = 1;
  }
  return;
}

