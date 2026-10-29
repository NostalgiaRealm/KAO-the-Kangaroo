/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401492 thunk_FUN_00418810
 * Signature and identifiers may be inferred. Body: 00401492-00401496
 * Decompiler message: 
 */

undefined4 thunk_FUN_00418810(void)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 unaff_ESI;
  undefined4 uVar6;
  int iVar7;
  
  if (DAT_004ce228 != 0) {
    DAT_004ce228 = 0;
    DAT_00522d40 = timeGetTime();
  }
  timeGetTime();
  uVar1 = __ftol();
  if (uVar1 < DAT_00522cc0) {
    if (uVar1 == DAT_00522d2c) {
      return 1;
    }
    if ((uVar1 == 1) && (DAT_005edfac == 0)) {
      thunk_FUN_0049ce00(DAT_00522d3c,0);
      thunk_FUN_0049ce00(DAT_00522d38,0);
    }
    DAT_00522d2c = uVar1;
    iVar2 = FUN_004b2fda(DAT_00522d34,uVar1);
    (*DAT_005ccdc8)(&stack0xffffffec);
    if (iVar2 != 0) {
      iVar7 = iVar2 + 0x28;
      uVar3 = CallDLL(unaff_ESI,iVar2,4,iVar7,iVar2,0);
      uVar4 = CallDLL(iVar7);
      CallDLL(uVar4,uVar3);
      (*DAT_005ccd88)(1,0,0xffff);
      uVar5 = (*DAT_005ccd5c)(uVar4,0,0,0x140,0xf0,0xcc0020);
      uVar5 = (*DAT_005ccd58)(uVar5);
      uVar6 = 0;
      CallDLL(unaff_ESI,0,0,uVar5);
      CallDLL(uVar4);
      CallDLL(uVar3);
      (*DAT_005ccdcc)(uVar6);
      (*DAT_005ccd50)();
      return 1;
    }
  }
  else if (DAT_005edfac == 0) {
    thunk_FUN_0049ce40(DAT_00522d3c);
    thunk_FUN_0049ce40(DAT_00522d38);
  }
  return 0;
}

