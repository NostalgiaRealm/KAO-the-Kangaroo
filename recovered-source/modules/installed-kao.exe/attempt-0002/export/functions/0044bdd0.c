/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044bdd0 reviewed_ilt_target_0044bdd0
 * Signature and identifiers may be inferred. Body: 0044bdd0-0044c065
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_0044bdd0(int param_1)

{
  undefined2 uVar1;
  bool bVar2;
  int iVar3;
  undefined4 uStack_c;
  float fStack_8;
  undefined4 uStack_4;
  
  if (DAT_0055b07c == 0) {
    uStack_c = DAT_0057d768;
    fStack_8 = DAT_0057d76c;
    uStack_4 = DAT_0057d770;
    uVar1 = DAT_0057d774._2_2_;
  }
  else {
    fStack_8 = DAT_00578d28 + 100.0;
    uStack_c = DAT_00578d24;
    uStack_4 = DAT_00578d2c;
    uVar1 = DAT_00578d1c._2_2_;
  }
  thunk_FUN_0049f880(&uStack_c,uVar1);
  iVar3 = thunk_FUN_0044aad0();
  if (iVar3 != 0) {
    return 1;
  }
  if (DAT_0055a6b0 == 1) {
    if (param_1 == 1) {
      return 1;
    }
    if (param_1 == 2) {
      return 1;
    }
    iVar3 = thunk_FUN_0045c520();
    if ((iVar3 == 0) || (iVar3 = _strncmp(&DAT_0055a888,s_movies_outro_004d3178,0xc), iVar3 != 0)) {
      bVar2 = true;
      DAT_0055a6b0 = 0;
    }
    else {
      thunk_FUN_0045d1c0();
      thunk_FUN_004b1a70(0);
      DAT_00557d38 = 0xe;
      bVar2 = false;
      DAT_0055a6b0 = 0;
    }
  }
  else {
    bVar2 = false;
  }
  if (DAT_006473cc != 0) {
    thunk_FUN_004aea00();
  }
  if ((DAT_005581a8 != 0) && (bVar2)) {
    if (DAT_005581c4 != 0) {
      thunk_FUN_004a79b0();
    }
    DAT_00557d38 = 6;
    return 0;
  }
  if ((((DAT_0055ace8 == 0) && (bVar2)) || ((DAT_00557d40 != 0 && (DAT_005581b8 != 0)))) ||
     ((DAT_006473cc == 2 && (bVar2)))) {
    DAT_0055a6b0 = 0;
    if (DAT_006473cc == 2) {
      if (DAT_00557d40 != 0) {
        DAT_005581b8 = 0;
        DAT_00557d40 = 0;
        return 0;
      }
      DAT_00557d40 = 1;
      thunk_FUN_0045a1c0(&PTR_s__Continue__004d88d0,thunk_FUN_00449b50,0,0xffffffff,0);
      return 0;
    }
    if (DAT_00557d40 == 0) {
      if ((((0 < DAT_004daad0) || (DAT_0055b07c == 0)) && (iVar3 = thunk_FUN_004541c0(), iVar3 == 0)
          ) && ((iVar3 = thunk_FUN_00457b50(), iVar3 == 0 && (DAT_005581f0 == 0)))) {
        if (DAT_00632cb4 == 0) {
          thunk_FUN_004a4d50();
          thunk_FUN_0049fde0();
        }
        DAT_00632cb4 = DAT_00632cb4 | 2;
        DAT_00557d40 = 1;
        if (DAT_00558194 == 0) {
          thunk_FUN_0045a1c0(&PTR_s__Continue__004d8078,thunk_FUN_00449b50,1,0xffffffff,0);
          return 0;
        }
        thunk_FUN_0045a1c0(&PTR_s__Continue__004d7f70,thunk_FUN_00449b50,1,0xffffffff,0);
        return 0;
      }
    }
    else {
      DAT_005581b8 = 0;
      DAT_00632cb4 = DAT_00632cb4 & 0xfffffffd;
      if (DAT_00632cb4 == 0) {
        thunk_FUN_004a4dc0();
        thunk_FUN_0049fe00();
        thunk_FUN_0046d8b0();
      }
      DAT_00557d40 = 0;
    }
  }
  return 0;
}

