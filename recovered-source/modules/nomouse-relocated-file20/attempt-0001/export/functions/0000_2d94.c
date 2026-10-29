/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:2d94 FUN_0000_2d94
 * Signature and identifiers may be inferred. Body: 0000:2d94-0000:2de4
 * Decompiler message: 
 */

/* WARNING: Unable to track spacebase fully for stack */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * __cdecl16far FUN_0000_2d94(void)

{
  undefined1 *puVar1;
  code *pcVar2;
  undefined2 uVar3;
  int iVar4;
  undefined1 *puVar5;
  
  FUN_0000_2d5f();
  puVar5 = (undefined1 *)0x153;
  for (iVar4 = 0x2c4e; iVar4 != 0; iVar4 = iVar4 + -1) {
    puVar1 = puVar5;
    puVar5 = puVar5 + 1;
    *puVar1 = 0;
  }
  FUN_0000_331e();
  pcVar2 = (code *)swi(0x21);
  (*pcVar2)();
  FUN_0000_2fa8();
  uVar3 = DAT_0000_0092;
  iVar4 = DAT_0000_0090;
  _DAT_d000_b42f = 0x21cd;
  *(undefined2 *)(DAT_0000_0090 + -2) = 0xdb33;
  *(undefined2 *)(iVar4 + -4) = 0xff;
  return (undefined *)&DAT_0000_4cff;
}

