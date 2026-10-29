/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004017ad thunk_FUN_0049bfc0
 * Signature and identifiers may be inferred. Body: 004017ad-004017b1
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

int thunk_FUN_0049bfc0(int param_1)

{
  char cVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  uint uVar9;
  uint uVar10;
  undefined4 *puVar11;
  char *pcVar12;
  uint *puVar13;
  undefined4 *puVar14;
  uint uStack_2080;
  uint uStack_207c;
  byte abStack_2078 [4];
  uint *puStack_2074;
  byte abStack_2070 [4];
  byte abStack_206c [4];
  uint uStack_2068;
  undefined4 *puStack_2064;
  char acStack_2060 [4];
  char acStack_205c [4];
  undefined4 *puStack_2058;
  char acStack_2054 [4];
  int iStack_2050;
  int iStack_204c;
  int iStack_2048;
  int iStack_2044;
  int iStack_2040;
  int iStack_203c;
  undefined2 uStack_2038;
  int iStack_2036;
  undefined4 uStack_2032;
  undefined4 uStack_202e;
  undefined4 uStack_202a;
  uint uStack_2026;
  int iStack_2022;
  undefined2 uStack_201e;
  undefined2 uStack_201c;
  undefined4 uStack_201a;
  int iStack_2016;
  int iStack_2012;
  uint uStack_200e;
  undefined4 uStack_200a;
  undefined4 uStack_2006;
  char acStack_2000 [1024];
  char acStack_1c00 [1024];
  undefined4 uStack_1800;
  undefined4 uStack_4;
  
  uStack_4 = 0x49bfca;
  iStack_2048 = (*DAT_005ccd64)();
  uVar3 = (*DAT_005ccd58)();
  uStack_2068 = uVar3;
  iVar4 = (*DAT_005ccd5c)();
  iVar5 = iVar4 * uVar3 * 3;
  iStack_2044 = iVar5;
  puStack_2064 = (undefined4 *)
                 thunk_FUN_0049a380(iVar5,0x1d,s_C__Tate_Tatuator_denis_asrc_scap_004df0a0);
  (*DAT_005ccd6c)(acStack_2054,abStack_2070,acStack_205c,abStack_2078,acStack_2060,abStack_206c);
  if (0x800 < uVar3) {
    return -1;
  }
  iStack_2036 = iVar4 * uVar3 * 3 + 0x36;
  uStack_2038 = 0x4d42;
  uStack_200a = 0x1000000;
  uStack_2006 = 0x1000000;
  uStack_2032 = 0;
  uStack_202e = 0x36;
  uStack_202a = 0x28;
  uStack_201e = 1;
  uStack_201c = 0x18;
  uStack_201a = 0;
  uStack_2026 = uVar3;
  iStack_2022 = iVar4;
  iStack_2016 = iVar5;
  iStack_2012 = iVar4;
  uStack_200e = uVar3;
  do {
    if (param_1 == 0) {
      FUN_004b364e(acStack_1c00,s_grab_04i_bmp_004d2f24,DAT_005ccf70);
    }
    else {
      FUN_004b364e(acStack_1c00,s__s__04i_bmp_004df090,param_1);
    }
    if (DAT_005cce4c == 0) {
      FUN_004b364e(acStack_2000,s__s_screens__s_004df080,&DAT_00559ca0,acStack_1c00);
    }
    else {
      uVar9 = 0xffffffff;
      pcVar8 = acStack_1c00;
      do {
        pcVar12 = pcVar8;
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        pcVar12 = pcVar8 + 1;
        cVar1 = *pcVar8;
        pcVar8 = pcVar12;
      } while (cVar1 != '\0');
      uVar9 = ~uVar9;
      pcVar8 = pcVar12 + -uVar9;
      pcVar12 = acStack_2000;
      for (uVar10 = uVar9 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
        *(undefined4 *)pcVar12 = *(undefined4 *)pcVar8;
        pcVar8 = pcVar8 + 4;
        pcVar12 = pcVar12 + 4;
      }
      for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
        *pcVar12 = *pcVar8;
        pcVar8 = pcVar8 + 1;
        pcVar12 = pcVar12 + 1;
      }
    }
    iVar5 = FUN_004b4199(acStack_2000,&DAT_004d30f8);
    iStack_204c = DAT_005ccf70;
    if (iVar5 == 0) {
      iVar5 = FUN_004b4199(acStack_2000,&DAT_004dee20);
      iStack_2040 = iVar5;
      if (iVar5 == 0) {
        thunk_FUN_0042ec60(s_scapture__unable_to_create_file___004df050,acStack_2000);
      }
      FUN_004b3eeb(&uStack_2038,0x36,1,iVar5);
      iVar6 = (*DAT_005ccd48)();
      if (iVar6 == 0) {
        thunk_FUN_0042ec60(s_scapture__unable_to_lock_framebu_004df020);
      }
      iVar7 = (*DAT_005ccd60)();
      puStack_2058 = puStack_2064;
      if (-1 < iVar4 + -1) {
        iStack_203c = -iVar7;
        puStack_2074 = (uint *)((iVar4 + -1) * iVar7 + iVar6);
        iStack_2050 = iVar4;
        do {
          if (iStack_2048 == 0x10) {
            if (uVar3 != 0) {
              pcVar8 = (char *)((int)&uStack_1800 + 1);
              puVar13 = puStack_2074;
              uStack_207c = uVar3;
              do {
                uVar2 = (ushort)*puVar13;
                puVar13 = (uint *)((int)puVar13 + 2);
                pcVar8[-1] = (char)(uVar2 >> (abStack_206c[0] & 0x1f)) <<
                             (8U - acStack_2060[0] & 0x1f);
                *pcVar8 = (char)(uVar2 >> (abStack_2078[0] & 0x1f)) << (8U - acStack_205c[0] & 0x1f)
                ;
                pcVar8[1] = (char)(uVar2 >> (abStack_2070[0] & 0x1f)) <<
                            (8U - acStack_2054[0] & 0x1f);
                uStack_207c = uStack_207c - 1;
                uVar3 = uStack_2068;
                pcVar8 = pcVar8 + 3;
              } while (uStack_207c != 0);
            }
          }
          else if (iStack_2048 == 0x18) {
            if (uVar3 != 0) {
              uStack_207c = uVar3 + 1 >> 1;
              pcVar8 = (char *)((int)&uStack_1800 + 1);
              puVar13 = puStack_2074;
              do {
                uVar2 = *(ushort *)((int)puVar13 + 2);
                uVar3 = *puVar13;
                pcVar8[-1] = (char)(uVar3 >> (abStack_206c[0] & 0x1f)) <<
                             (8U - acStack_2060[0] & 0x1f);
                *pcVar8 = (char)(uVar3 >> (abStack_2078[0] & 0x1f)) << (8U - acStack_205c[0] & 0x1f)
                ;
                uVar9 = (uint)(ushort)puVar13[1] << 8 | (uint)(uVar2 >> 8);
                pcVar8[1] = (char)(uVar3 >> (abStack_2070[0] & 0x1f)) <<
                            (8U - acStack_2054[0] & 0x1f);
                pcVar8[2] = (char)(uVar9 >> (abStack_206c[0] & 0x1f)) <<
                            (8U - acStack_2060[0] & 0x1f);
                pcVar8[3] = (char)(uVar9 >> (abStack_2078[0] & 0x1f)) <<
                            (8U - acStack_205c[0] & 0x1f);
                uStack_207c = uStack_207c - 1;
                pcVar8[4] = (char)(uVar9 >> (abStack_2070[0] & 0x1f)) <<
                            (8U - acStack_2054[0] & 0x1f);
                pcVar8 = pcVar8 + 6;
                uVar3 = uStack_2068;
                puVar13 = (uint *)((int)puVar13 + 6);
              } while (uStack_207c != 0);
            }
          }
          else if ((iStack_2048 == 0x20) && (uVar3 != 0)) {
            pcVar8 = (char *)((int)&uStack_1800 + 1);
            puVar13 = puStack_2074;
            uStack_2080 = uVar3;
            do {
              uVar3 = *puVar13;
              puVar13 = puVar13 + 1;
              pcVar8[-1] = (char)(uVar3 >> (abStack_206c[0] & 0x1f)) <<
                           (8U - acStack_2060[0] & 0x1f);
              *pcVar8 = (char)(uVar3 >> (abStack_2078[0] & 0x1f)) << (8U - acStack_205c[0] & 0x1f);
              uStack_2080 = uStack_2080 - 1;
              pcVar8[1] = (char)(uVar3 >> (abStack_2070[0] & 0x1f)) << (8U - acStack_2054[0] & 0x1f)
              ;
              pcVar8 = pcVar8 + 3;
              uVar3 = uStack_2068;
            } while (uStack_2080 != 0);
          }
          uVar9 = uVar3 * 3;
          puVar11 = &uStack_1800;
          puVar14 = puStack_2058;
          for (uVar10 = uVar9 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
            *puVar14 = *puVar11;
            puVar11 = puVar11 + 1;
            puVar14 = puVar14 + 1;
          }
          puStack_2058 = (undefined4 *)((int)puStack_2058 + uVar9);
          for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
            *(undefined1 *)puVar14 = *(undefined1 *)puVar11;
            puVar11 = (undefined4 *)((int)puVar11 + 1);
            puVar14 = (undefined4 *)((int)puVar14 + 1);
          }
          puStack_2074 = (uint *)((int)puStack_2074 + iStack_203c);
          iStack_2050 = iStack_2050 + -1;
        } while (iStack_2050 != 0);
        iStack_2050 = 0;
        iVar5 = iStack_2040;
      }
      FUN_004b3eeb(puStack_2064,iStack_2044,1,iVar5);
      FUN_004b40cc(iVar5);
      thunk_FUN_0049a740(puStack_2064,0x7d,s_C__Tate_Tatuator_denis_asrc_scap_004df0a0);
      (*DAT_005ccd4c)();
      return iStack_204c;
    }
    FUN_004b40cc(iVar5);
    DAT_005ccf70 = DAT_005ccf70 + 1;
  } while( true );
}

