/* Module: nomouse-relocated-cs1000; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 1000:2de5 FUN_1000_2de5
 * Signature and identifiers may be inferred. Body: 1000:2de5-1000:2df1
 * Decompiler message: 
 */

void FUN_1000_2de5(void)

{
  undefined1 in_AL;
  uint uVar1;
  byte bVar2;
  int unaff_SI;
  undefined2 unaff_DS;
  
  uVar1 = CONCAT11(in_AL,in_AL) & 0xfff;
  uVar1 = CONCAT11((char)(uVar1 >> 8),(byte)uVar1 >> 4) | 0x3030;
  if (0x39 < (byte)uVar1) {
    uVar1 = CONCAT11((char)(uVar1 >> 8),(byte)uVar1 + 7);
  }
  bVar2 = (byte)(uVar1 >> 8);
  if (0x39 < bVar2) {
    uVar1 = CONCAT11(bVar2 + 7,(char)uVar1);
  }
  *(uint *)(unaff_SI + 2) = uVar1;
  return;
}

