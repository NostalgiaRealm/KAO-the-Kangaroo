/* Module: nomouse-relocated-cs1000; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 1000:30e3 FUN_1000_30e3
 * Signature and identifiers may be inferred. Body: 1000:30e3-1000:311d
 * Decompiler message: 
 */

void __cdecl16near FUN_1000_30e3(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  code *pcVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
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
    puVar5 = (undefined1 *)0x30d4;
    puVar6 = (undefined1 *)0x3;
    for (iVar4 = 0xe; iVar4 != 0; iVar4 = iVar4 + -1) {
      puVar2 = puVar6;
      puVar6 = puVar6 + 1;
      puVar1 = puVar5;
      puVar5 = puVar5 + 1;
      *puVar2 = *puVar1;
    }
    *(undefined1 *)0x30e2 = 1;
  }
  return;
}

