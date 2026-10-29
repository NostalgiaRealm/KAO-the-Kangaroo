/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:12fb FUN_0000_12fb
 * Signature and identifiers may be inferred. Body: 0000:12fb-0000:131f
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_12fb(void)

{
  int in_BX;
  int unaff_SI;
  int iVar1;
  undefined2 unaff_ES;
  undefined2 unaff_DS;
  undefined2 uVar2;
  
  *(undefined1 *)0x1f6 = ((undefined *)&DAT_0000_1210)[in_BX];
  *(undefined1 *)0x201 = ((undefined *)&DAT_0000_121a)[unaff_SI];
  FUN_0000_13b1();
  uVar2 = (undefined2)((ulong)*(undefined4 *)((undefined *)&DAT_0000_121b + unaff_SI) >> 0x10);
  iVar1 = (int)*(undefined4 *)((undefined *)&DAT_0000_121b + unaff_SI);
  *(undefined2 *)0x1f8 = *(undefined2 *)(iVar1 + 6);
  *(undefined2 *)0x1fa = uVar2;
  *(undefined2 *)0x1fc = *(undefined2 *)(iVar1 + 8);
  *(undefined2 *)0x1fe = uVar2;
  return;
}

