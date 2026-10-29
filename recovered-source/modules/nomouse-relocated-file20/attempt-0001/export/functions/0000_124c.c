/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:124c FUN_0000_124c
 * Signature and identifiers may be inferred. Body: 0000:124c-0000:12bf
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_124c(void)

{
  code *pcVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined2 unaff_DS;
  undefined1 uVar5;
  
  pcVar1 = (code *)swi(0x2f);
  (*pcVar1)();
  FUN_0000_1407();
  if (*(char *)0x1df == '\x01') {
LAB_0000_12ac:
    FUN_0000_143f();
    FUN_0000_1428();
    return;
  }
  iVar3 = 0;
  pcVar1 = (code *)swi(0x2f);
  (*pcVar1)();
  if (iVar3 != 0) {
    ((char *)s_Checking_CD_ROM__This_will_take_1_0000_11be)[0x51] = (char)iVar3;
    pcVar1 = (code *)swi(0x2f);
    (*pcVar1)();
    pcVar1 = (code *)swi(0x2f);
    (*pcVar1)();
    uVar4 = 0;
    uVar5 = false;
    uVar2 = (uint)(byte)((char *)s_Checking_CD_ROM__This_will_take_1_0000_11be)[0x51];
    do {
      FUN_0000_12fb();
      FUN_0000_1320();
      if (!(bool)uVar5) goto LAB_0000_12ac;
      uVar5 = 0xfffa < uVar4;
      uVar4 = uVar4 + 5;
      uVar2 = uVar2 - 1;
    } while (uVar2 != 0);
  }
  FUN_0000_1428();
  return;
}

