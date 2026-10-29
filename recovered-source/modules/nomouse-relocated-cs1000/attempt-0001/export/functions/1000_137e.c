/* Module: nomouse-relocated-cs1000; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 1000:137e FUN_1000_137e
 * Signature and identifiers may be inferred. Body: 1000:137e-1000:13b0
 * Decompiler message: 
 */

void __cdecl16near FUN_1000_137e(void)

{
  code *pcVar1;
  undefined2 in_AX;
  undefined2 in_DX;
  undefined2 unaff_DS;
  undefined1 in_CF;
  
  *(undefined2 *)0x214 = in_AX;
  *(undefined2 *)0x216 = in_DX;
  *(undefined2 *)0x20e = 0x21e;
  *(undefined2 *)0x210 = 0x1000;
  *(undefined2 *)0x212 = 1;
  *(undefined2 *)0x203 = 0;
  pcVar1 = (code *)swi(0x2f);
  (*pcVar1)();
  if ((!(bool)in_CF) && ((*(uint *)0x203 & 0x8000) == 0)) {
    return;
  }
  return;
}

