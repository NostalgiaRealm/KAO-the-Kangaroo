// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040186b

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004689f0(void)

{
  int iVar1;
  float *pfVar2;
  float fStack_94;
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  float afStack_84 [4];
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  int iStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_3c;
  undefined1 auStack_1c [28];
  
  if (DAT_004daad0 != 0) {
    iVar1 = thunk_FUN_004a09f0(&fStack_88,&DAT_00578d24);
    if (iVar1 == 0) {
      DAT_00578d94 = 0;
    }
    else {
      if (DAT_00578d94 == 0) {
        fStack_90 = fStack_88 + _DAT_004c7684;
        pfVar2 = afStack_84;
        for (iVar1 = 0x1a; iVar1 != 0; iVar1 = iVar1 + -1) {
          *pfVar2 = 0.0;
          pfVar2 = pfVar2 + 1;
        }
        fStack_8c = DAT_00578d2c;
        afStack_84[2] = DAT_00578d2c;
        fStack_64 = DAT_00578d2c;
        afStack_84[1] = DAT_00578d28;
        fStack_94 = DAT_00578d24;
        afStack_84[0] = DAT_00578d24;
        fStack_6c = DAT_00578d24;
        fStack_68 = fStack_90;
        thunk_FUN_004764e0(0x19,afStack_84,0,1);
      }
      DAT_00578d94 = 1;
    }
    if (DAT_00565fb8 == 0) {
      DAT_00578d90 = 0;
      if (DAT_00578df8 != 0) {
        thunk_FUN_0049e950(DAT_004dab00,1);
        DAT_004dab00 = 0xffffffff;
        thunk_FUN_0049e620(DAT_00566b78,0,0,0,0,1);
      }
    }
    else {
      if (DAT_00578d90 == 0) {
        afStack_84[1] = DAT_00578d28;
        fStack_94 = DAT_00578d24;
        afStack_84[0] = DAT_00578d24;
        fStack_6c = DAT_00578d24;
        fStack_8c = DAT_00578d2c;
        fStack_90 = DAT_00566a7c;
        afStack_84[2] = DAT_00578d2c;
        fStack_68 = DAT_00566a7c;
        fStack_64 = DAT_00578d2c;
        thunk_FUN_004764e0(0x19,afStack_84,0,1);
        DAT_004dab00 = thunk_FUN_0049e620(DAT_005669ac,0,0,0,&DAT_00578df8,1);
      }
      DAT_00578d90 = 1;
    }
    if (DAT_00557d3c % 0x14 == 0) {
      fStack_94 = DAT_00578d24;
      fStack_8c = DAT_00578d2c;
      fStack_90 = DAT_00566a7c;
      if (DAT_00565fb8 != 0) {
        iVar1 = thunk_FUN_00444d60(&fStack_94,auStack_1c,0,0x42480000);
        if ((iVar1 != 0) && (DAT_00578d28 < fStack_90)) {
          afStack_84[0] = fStack_94;
          afStack_84[1] = fStack_90;
          afStack_84[2] = fStack_8c;
          iStack_50 = 0x20;
          uStack_4c = 0x82;
          uStack_48 = 0x1e;
          thunk_FUN_004764e0(6,afStack_84,0,1);
          if (DAT_00557d3c % 200 != 0) {
            afStack_84[3] = DAT_00578d24 - _DAT_004c71dc;
            fStack_74 = DAT_00578d28;
            fStack_70 = DAT_00578d2c - _DAT_004c71dc;
            fStack_68 = fStack_90;
            uStack_3c = 0;
            fStack_6c = fStack_94 + _DAT_004c71dc;
            fStack_64 = fStack_8c + _DAT_004c71dc;
            iStack_50 = thunk_FUN_00499240(2);
            iStack_50 = iStack_50 + 2;
            uStack_4c = 1;
            uStack_44 = 1;
            thunk_FUN_004764e0(5,afStack_84,0,1);
          }
        }
      }
    }
    if (DAT_00557d3c == 0) {
      afStack_84[0] = DAT_00578d24;
      afStack_84[1] = DAT_00578d28;
      afStack_84[2] = DAT_00578d2c;
      thunk_FUN_004764e0(0x1b,afStack_84,0,1);
    }
  }
  return;
}


