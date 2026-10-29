/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:2df2 FUN_0000_2df2
 * Signature and identifiers may be inferred. Body: 0000:2df2-0000:2e12
 * Decompiler message: 
 */

void __cdecl16near FUN_0000_2df2(void)

{
  undefined1 in_AL;
  uint uVar1;
  byte bVar2;
  uint *unaff_SI;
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
  *unaff_SI = uVar1;
  return;
}

