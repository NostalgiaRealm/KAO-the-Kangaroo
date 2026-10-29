/* Module: nomouse-relocated-cs1000; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 1000:1320 FUN_1000_1320
 * Signature and identifiers may be inferred. Body: 1000:1320-1000:137d
 * Decompiler message: 
 */

undefined2 __cdecl16near FUN_1000_1320(void)

{
  code *pcVar1;
  uint uVar2;
  undefined2 uVar3;
  byte in_CL;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined1 uVar8;
  bool bVar9;
  undefined2 uVar10;
  
  uVar4 = (uint)in_CL;
  uVar8 = 0xbe < in_CL;
  s_x__LASERLOK_LASERLOK_IN_1000_30bc[0] = in_CL + 0x41;
  iVar6 = 10;
  iVar7 = 3;
  uVar2 = DAT_1000_01f2;
  uVar5 = DAT_1000_01f4;
  do {
    while( true ) {
      FUN_1000_137e(iVar6,uVar5,uVar4);
      if ((bool)uVar8) break;
      bVar9 = 0xfffe < uVar2;
      uVar2 = uVar2 + 1;
      uVar8 = CARRY2(uVar5,(uint)bVar9);
      uVar5 = uVar5 + bVar9;
      iVar6 = iVar6 + -1;
      if (iVar6 == 0) {
        uVar10 = 0x1000;
        iVar6 = 5;
        do {
          pcVar1 = (code *)swi(0x21);
          uVar3 = (*pcVar1)(uVar4,uVar10);
          if (!(bool)uVar8) {
            pcVar1 = (code *)swi(0x21);
            (*pcVar1)();
            return 0;
          }
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
        return uVar3;
      }
    }
    iVar7 = iVar7 + -1;
    uVar8 = true;
  } while (iVar7 != 0);
  return 1;
}

