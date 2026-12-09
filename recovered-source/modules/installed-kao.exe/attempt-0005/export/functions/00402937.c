/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402937 thunk_FUN_00448d60
 * Signature and identifiers may be inferred. Body: 00402937-0040293b
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00448d60(void)

{
  DWORD DVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  undefined *puVar5;
  uint uStack_804;
  undefined1 auStack_800 [1024];
  undefined1 auStack_400 [1024];
  
  DAT_005b4598 = 0;
  DAT_005b459c = 0;
  DAT_00632c7c = 0;
  DAT_00632c94 = 0;
  DAT_00632c80 = 0;
  DAT_00632c90 = 0;
  DAT_00628c78 = 0;
  DAT_00632cc4 = 0;
  DAT_00632cc8 = 0;
  DAT_00632ccc = 0;
  DAT_00632cd0 = 0;
  thunk_FUN_00426e90(s___Ini_004d2f14);
  (*DAT_005ccda8)(0xf,0);
  (*DAT_005ccda8)(5,0);
  (*DAT_005ccda8)(4,1);
  (*DAT_005ccda8)(1,1);
  (*DAT_005ccda8)(2,7);
  (*DAT_005ccda8)(3,0);
  (*DAT_005ccda8)(7,0);
  (*DAT_005ccda8)(0xc,0);
  (*DAT_005ccda8)(0xb,0);
  (*DAT_005ccda8)(0xd,0);
  (*DAT_005ccda8)(0xe,0);
  thunk_FUN_00494cc0();
  if (DAT_006473cc == 0) {
    thunk_FUN_004a3190();
    if (DAT_006473cc == 0) {
      if (DAT_0055acf8 == 0) {
        (*DAT_005ccda8)(7,0);
        DAT_004de7e8 = 32767.0;
      }
      else {
        (*DAT_005ccda8)(7,1);
        (*DAT_005ccdbc)((float)_DAT_0055b1cc,(float)DAT_0055b1c8);
        (*DAT_005ccdc0)(DAT_0055ace4);
        if (DAT_0055ae50 == 0) {
          DAT_004de7e8 = 32767.0;
        }
        else {
          DAT_004de7e8 = (float)DAT_0055b1c8;
        }
      }
    }
  }
  (*DAT_005ccd90)();
  if (DAT_006473cc < 1) {
    if (DAT_004d0c7c != 0) {
      thunk_FUN_004a3110();
    }
    (*DAT_005ccda8)(4,1);
    (*DAT_005ccda8)(5,0);
    (*DAT_005ccda8)(1,1);
    (*DAT_005ccda8)(2,7);
    (*DAT_005ccda8)(3,0);
    thunk_FUN_004a9ce0();
    thunk_FUN_00499720();
    thunk_FUN_00426e90(s___world_visualize__0_004d2ef8);
    thunk_FUN_004aa3b0(0);
    thunk_FUN_0041a680(0);
    thunk_FUN_00418a20(0);
    (*DAT_005ccda8)(1,1);
    thunk_FUN_00426e90(s___characters_visualize__0_004d2ed8);
    thunk_FUN_0043c040(0);
    thunk_FUN_00426e90(s___denis_visualize__0_004d2ebc);
    thunk_FUN_0046bfc0(0);
    thunk_FUN_004a46c0(0);
    thunk_FUN_0045d030(0);
    (*DAT_005ccda8)(1,0);
    (*DAT_005ccda8)(2,5);
    thunk_FUN_00426e90(s___world_visualize__1_004d2ea0);
    thunk_FUN_004aa3b0(1);
    thunk_FUN_0041a680(1);
    thunk_FUN_00418a20(1);
    thunk_FUN_00426e90(s___characters_visualize__1_004d2e80);
    (*DAT_005ccda8)(2,5);
    (*DAT_005ccda8)(5,2);
    thunk_FUN_0043c040(1);
    thunk_FUN_0046bfc0(1);
    thunk_FUN_004a46c0(1);
    thunk_FUN_0045d030(1);
    (*DAT_005ccda8)(7,0);
    DAT_004de7e8 = 32767.0;
    thunk_FUN_00426e90(s___sea_004d2e78);
    thunk_FUN_004a0470();
    if (DAT_0055acf8 == 0) {
      (*DAT_005ccda8)(7,0);
      DAT_004de7e8 = 32767.0;
    }
    else {
      (*DAT_005ccda8)(7,1);
      (*DAT_005ccdbc)((float)_DAT_0055b1cc,(float)DAT_0055b1c8);
      (*DAT_005ccdc0)(DAT_0055ace4);
      if (DAT_0055ae50 == 0) {
        DAT_004de7e8 = 32767.0;
      }
      else {
        DAT_004de7e8 = (float)DAT_0055b1c8;
      }
    }
    thunk_FUN_00426e90(s___particle_004d2e68);
    thunk_FUN_00496e50();
    thunk_FUN_00426e90(s___denis_shadow_004d2e54);
    thunk_FUN_0046cf70(DAT_005581a8);
    thunk_FUN_00426e90(s___characters_shadow_004d2e38);
    thunk_FUN_0043c400();
    thunk_FUN_00426e90(s___flares_004d2e2c);
    thunk_FUN_00444630();
    (*DAT_005ccda8)(7,0);
    DAT_004de7e8 = 32767.0;
    thunk_FUN_00426e90(s___misc_004d2e20);
    if (DAT_0055b07c != 0) {
      thunk_FUN_00454010(DAT_004daad0);
    }
    thunk_FUN_00493e20();
    thunk_FUN_0040f2e0();
    if (DAT_0055b07c != 0) {
      thunk_FUN_0041ab90();
    }
    thunk_FUN_0041aec0();
    thunk_FUN_004290a0();
    if (DAT_00557d44 != 0) {
      thunk_FUN_004538a0();
    }
    thunk_FUN_00451cd0();
    thunk_FUN_00451e10();
    thunk_FUN_00451eb0();
    thunk_FUN_00452190();
    if (DAT_0063552c == 0) {
      thunk_FUN_00453dd0();
    }
  }
  else {
    thunk_FUN_004ae130();
  }
  if (((DAT_006473cc < 3) && (DAT_00557d40 != 0)) && (((byte)DAT_00632cb4 & 0x18) == 0)) {
    thunk_FUN_00459e40();
  }
  if ((DAT_006473cc == 0) && (DAT_0055a0c8 != 0)) {
    thunk_FUN_004578e0();
  }
  if (((byte)DAT_00632cb4 & 0x18) == 0) {
    iVar2 = thunk_FUN_0044ef10();
    iVar2 = iVar2 + -300000;
    if (iVar2 < 1) goto LAB_0044940a;
    if (iVar2 < 1000) {
      iVar2 = iVar2 * 0xc0;
      uStack_804 = (uint)(byte)(((char)(iVar2 / 1000) + (char)(iVar2 >> 0x1f)) -
                               (char)((longlong)iVar2 * 0x10624dd3 >> 0x3f));
    }
    else {
      uStack_804 = 0xc0;
    }
    thunk_FUN_00493df0(0x40000000);
    (*DAT_005ccda8)(5,2);
    (*DAT_005ccda8)(2,7);
    (*DAT_005ccda8)(1,1);
    thunk_FUN_004938b0(0,0,0x280,0x1e0,uStack_804 << 0x18,0,0,0,0x3f800000,0x3f800000);
  }
  else {
    thunk_FUN_00493df0(0x40200000);
    (*DAT_005ccda8)(5,2);
    (*DAT_005ccda8)(2,7);
    (*DAT_005ccda8)(1,0);
    thunk_FUN_004938b0(0,0,0x280,0x1e0,0x80000000,0,0,0,0x3f800000,0x3f800000);
    thunk_FUN_00493df0(0x40000000);
    if (((byte)DAT_00632cb4 & 0x10) == 0) {
      if (((byte)DAT_00632cb4 & 8) != 0) {
        thunk_FUN_004938b0(0,0,0x280,0x1e0,0x80000000,0,0,0,0x3f800000,0x3f800000);
        thunk_FUN_00451800(auStack_800,s__RemoveVMU__004d2de8,&DAT_004d2e18);
        FUN_004b364e(auStack_400,auStack_800,((int)DAT_004d8ef8 >> 1) + 0x41,(DAT_004d8ef8 & 1) + 1)
        ;
        thunk_FUN_00457bf0(auStack_400,0x140,100,0x3f19999a,0x3f19999a,0,0xffffffff,0,0,6);
      }
    }
    else {
      thunk_FUN_00451800(auStack_800,s__RemovePAD__004d2e08,&DAT_004d2e18);
      thunk_FUN_00457bf0(auStack_800,0x140,100,0x3f19999a,0x3f19999a,0,0xffffffff,0,0,6);
      thunk_FUN_00451800(auStack_800,s__ReinsertPAD__004d2df8,&DAT_004d2e18);
      DVar1 = timeGetTime();
      uVar3 = DVar1 % 1000;
      if (500 < uVar3) {
        uVar3 = 1000 - uVar3;
      }
      thunk_FUN_00457bf0(auStack_800,0x140,0xfa,0x3f19999a,0x3f19999a,0,
                         (uVar3 * 0xff) / 500 << 0x18 | 0xffffff,0,0,6);
    }
  }
  thunk_FUN_00493df0(0x41000000);
LAB_0044940a:
  if (DAT_006473b8 != 0) {
    timeGetTime();
    (*DAT_005ccda8)(5,2);
    (*DAT_005ccda8)(0x10,1);
    if (DAT_006473b8 == 1) {
      puVar5 = &DAT_004d2de0;
      pcVar4 = s__Loading__004d2dd4;
    }
    else {
      puVar5 = &DAT_004d2e18;
      pcVar4 = s__Saving__004d2dc8;
    }
    thunk_FUN_00451800(auStack_800,pcVar4,puVar5);
    thunk_FUN_00457bf0(auStack_800,0x140,0x17c,0x3f0f5c29,0x3f0f5c29,0,0xffff8080,0,0,6);
    (*DAT_005ccda8)(5,0);
    (*DAT_005ccda8)(0x10,0);
  }
  (*DAT_005ccd94)();
  return;
}

