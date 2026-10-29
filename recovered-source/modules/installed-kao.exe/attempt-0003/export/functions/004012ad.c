/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004012ad thunk_FUN_004ae130
 * Signature and identifiers may be inferred. Body: 004012ad-004012b1
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004ae130(void)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined1 uVar6;
  int iStack_28;
  undefined1 auStack_20 [32];
  
  if (DAT_006473c0 != 0) {
    uVar2 = CallDLL();
    uVar2 = uVar2 & 0x7ff;
    if (0x3ff < uVar2) {
      uVar2 = 0x800 - uVar2;
    }
    iVar4 = 0;
    if (0 < DAT_006473c0) {
      piVar3 = &DAT_00645264;
      do {
        if (iVar4 == DAT_006473c4) {
          uVar6 = 2;
        }
        else {
          uVar6 = *piVar3 != 0;
        }
        thunk_FUN_004addf0(iVar4,uVar6,uVar2 * 0xff >> 10);
        iVar4 = iVar4 + 1;
        piVar3 = piVar3 + 0x44;
      } while (iVar4 < DAT_006473c0);
    }
    (*DAT_005ccda8)(0x10,1);
    (*DAT_005ccda8)(1,0);
    thunk_FUN_004471e0(DAT_006473c8,0,DAT_00632c88,DAT_00628c74,0,0,DAT_00632c88,1);
    (*DAT_005ccda8)(5,2);
    iVar4 = DAT_006473c4;
    if (DAT_004d2d48 == 1) {
      iVar5 = 0;
    }
    else {
      iVar5 = (DAT_004d2d48 != 2) + 1;
    }
    if (0 < DAT_006473c0) {
      iStack_28 = DAT_006473c0;
      do {
        iStack_28 = iStack_28 + -1;
      } while (iStack_28 != 0);
    }
    (*DAT_005ccda8)(0x10,1);
    (*DAT_005ccda8)(5,2);
    (*DAT_005ccda8)(2,8);
    FUN_004b364e(auStack_20,&DAT_004cf118,_DAT_00644f74 & 0xff);
    (*DAT_005ccda8)(5,2);
    thunk_FUN_00457bf0(auStack_20,0x50,0x1a4,0x3f19999a,0x3f19999a,1,0xffffffff,1,0,0);
    (*DAT_005ccda8)(5,0);
    FUN_004b364e(auStack_20,&DAT_004cf118,_DAT_00647344 & 0xff);
    (*DAT_005ccda8)(5,2);
    thunk_FUN_00457bf0(auStack_20,0xdc,0x1a4,0x3f19999a,0x3f19999a,1,0xffffffff,1,0,0);
    (*DAT_005ccda8)(5,0);
    FUN_004b364e(auStack_20,&DAT_004cf118,DAT_00644dd8 & 0xffff);
    (*DAT_005ccda8)(5,2);
    thunk_FUN_00457bf0(auStack_20,0x17c,0x1a4,0x3f19999a,0x3f19999a,1,0xffffffff,1,0,0);
    (*DAT_005ccda8)(5,0);
    iVar1 = (&DAT_00645280)[iVar4 * 0x44 + iVar5];
    if (iVar1 < 0) {
      FUN_004b364e(auStack_20,&DAT_004cf118,
                   (&DAT_006452f8)[iVar4 * 0x44] + (&DAT_006452ec)[iVar4 * 0x44]);
    }
    else {
      FUN_004b364e(auStack_20,s__i__i_004e00c8,
                   (&DAT_006452f8)[iVar4 * 0x44] + (&DAT_006452ec)[iVar4 * 0x44],iVar1);
    }
    (*DAT_005ccda8)(5,2);
    thunk_FUN_00457bf0(auStack_20,0x235,0x5a,0x3f19999a,0x3f19999a,iVar1 < 0,0xffffffff,1,0,0);
    (*DAT_005ccda8)(5,0);
    iVar1 = (&DAT_0064528c)[iVar4 * 0x44 + iVar5];
    if (iVar1 < 0) {
      FUN_004b364e(auStack_20,&DAT_004cf118,
                   (&DAT_006452fc)[iVar4 * 0x44] + (&DAT_006452f0)[iVar4 * 0x44]);
    }
    else {
      FUN_004b364e(auStack_20,s__i__i_004e00c8,
                   (&DAT_006452fc)[iVar4 * 0x44] + (&DAT_006452f0)[iVar4 * 0x44],iVar1);
    }
    (*DAT_005ccda8)(5,2);
    thunk_FUN_00457bf0(auStack_20,0x235,200,0x3f19999a,0x3f19999a,iVar1 < 0,0xffffffff,1,0,0);
    (*DAT_005ccda8)(5,0);
    iVar5 = (&DAT_00645298)[iVar4 * 0x44 + iVar5];
    if (iVar5 < 0) {
      FUN_004b364e(auStack_20,&DAT_004cf118,
                   (&DAT_00645300)[iVar4 * 0x44] + (&DAT_006452f4)[iVar4 * 0x44]);
    }
    else {
      FUN_004b364e(auStack_20,s__i__i_004e00c8,
                   (&DAT_00645300)[iVar4 * 0x44] + (&DAT_006452f4)[iVar4 * 0x44],iVar5);
    }
    (*DAT_005ccda8)(5,2);
    thunk_FUN_00457bf0(auStack_20,0x235,0x136,0x3f19999a,0x3f19999a,iVar5 < 0,0xffffffff,1,0,0);
    (*DAT_005ccda8)(5,0);
    (*DAT_005ccda8)(0x10,0);
  }
  return;
}

