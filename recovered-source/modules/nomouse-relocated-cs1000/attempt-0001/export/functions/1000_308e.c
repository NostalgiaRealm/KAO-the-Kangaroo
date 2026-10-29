/* Module: nomouse-relocated-cs1000; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 1000:308e FUN_1000_308e
 * Signature and identifiers may be inferred. Body: 1000:308e-1000:30bb
 * Decompiler message: 
 */

void __cdecl16near FUN_1000_308e(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  code *pcVar3;
  uint uVar4;
  undefined2 in_BX;
  undefined1 *puVar5;
  undefined1 *puVar6;
  
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  puVar5 = (undefined1 *)0x81;
  uVar4 = (uint)*(byte *)0x80;
  if (0x12 < uVar4) {
    uVar4 = 0x13;
  }
  DAT_1000_307a = (char)uVar4;
  puVar6 = (undefined1 *)0x307b;
  if (DAT_1000_307a != '\0') {
    do {
      puVar1 = puVar5;
      puVar5 = puVar5 + 1;
      puVar2 = puVar6;
      puVar6 = puVar6 + 1;
      *puVar2 = *puVar1;
      uVar4 = uVar4 - 1;
    } while (uVar4 != 0);
  }
  return;
}

