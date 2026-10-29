/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000835f FUN_1000835f
 * Signature and identifiers may be inferred. Body: 1000835f-1000894f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_1000835f(void)

{
  short sVar1;
  ushort uVar2;
  ushort *puVar3;
  uint uVar4;
  char *pcVar5;
  int iVar6;
  DWORD DVar7;
  int local_20;
  DWORD local_1c;
  int local_18;
  DWORD local_14;
  uint local_10;
  uint local_c;
  
  FUN_10003483((uint *)s___AS___10016300);
  if (DAT_10015754 == 0) {
    puVar3 = FUN_10006cad();
    if ((((uint)puVar3 & 0xffff) == 0) && (sVar1 = FUN_10006551(), sVar1 == 0)) {
      uVar2 = FUN_10006e17();
      DAT_100158c4 = (byte)uVar2;
      if (DAT_100158c4 != 0) {
        FUN_10003483((uint *)s___ASFound__10016318);
        for (local_10 = 1; local_10 < DAT_100158c4 + 1; local_10 = local_10 + 1) {
          FUN_10006f31(local_10);
          uVar4 = FUN_100071e4();
          if ((uVar4 & 0xffff) == 0) {
            FUN_10007176();
            FUN_10003483((uint *)s_CD_Drive__10016324);
            FUN_10003483((uint *)&DAT_100183f8);
            FUN_10003483((uint *)&DAT_10016330);
            pcVar5 = FUN_1000ac90((uint *)PTR_s_HP_CD_Writer__100158b4);
            iVar6 = _strncmp(&DAT_100183f8,PTR_s_HP_CD_Writer__100158b4,(size_t)pcVar5);
            if (iVar6 == 0) {
              DAT_100158b8 = 1;
            }
            pcVar5 = FUN_1000ac90((uint *)PTR_s_V386_PHANTOM_CDROM_100158bc);
            iVar6 = _strncmp(&DAT_100183f8,PTR_s_V386_PHANTOM_CDROM_100158bc,(size_t)pcVar5);
            if (iVar6 == 0) {
              DAT_100158c0 = 1;
            }
            pcVar5 = FUN_1000ac90((uint *)PTR_s_ATAPI_CD_ROM_1C03_100158ac);
            iVar6 = _strncmp(&DAT_100183f8,PTR_s_ATAPI_CD_ROM_1C03_100158ac,(size_t)pcVar5);
            if (iVar6 != 0) {
              pcVar5 = FUN_1000ac90((uint *)PTR_s_SAMSUNG_CD_ROM_SC_140B_BS11_100158b0);
              iVar6 = _strncmp(&DAT_100183f8,PTR_s_SAMSUNG_CD_ROM_SC_140B_BS11_100158b0,
                               (size_t)pcVar5);
              if (iVar6 != 0) {
                local_c = 0;
                while ((local_c < 3 && (sVar1 = FUN_100073c2(), sVar1 != 0))) {
                  local_c = local_c + 1;
                }
                if ((DAT_1001572c == 1) || (uVar2 = FUN_100082f5(), uVar2 == DAT_10017ec8)) {
                  FUN_10008950();
                  sVar1 = FUN_100072e5();
                  if ((sVar1 == 0) && (sVar1 = FUN_100073c2(), sVar1 == 0)) {
                    FUN_10003483((uint *)s___ASCDFound__10016350);
                    uVar2 = 0;
                    iVar6 = FUN_10007ece();
                    if (iVar6 != 0) {
                      uVar2 = 1;
                      goto LAB_100088fb;
                    }
                    FUN_100080c7();
                    FUN_10003483((uint *)s___ASection1__10016360);
                    iVar6 = FUN_10007d69(DAT_100157ca + 1);
                    if (iVar6 == 0) {
                      local_14 = GetTickCount();
                      local_18 = 0;
                      local_c = (uint)DAT_100157ca;
                      goto LAB_1000867d;
                    }
                    uVar2 = 0;
                    goto LAB_100088fb;
                  }
                  break;
                }
              }
            }
          }
          FUN_10003483((uint *)s___ASNextCD__10016334);
        }
      }
      FUN_1000656e();
    }
  }
  else {
    FUN_10003483((uint *)s__EmulNOMOUSE__10016308);
  }
  DAT_10015890 = 1;
  FUN_10003483((uint *)s___ASNotFound__10016340);
  return 1;
LAB_1000867d:
  if (local_c <= DAT_100157c8) goto LAB_1000875c;
  uVar2 = FUN_100072e5();
  uVar2 = uVar2 | DAT_100158d0;
  if (uVar2 == 0) {
    local_18 = local_18 + 1;
    if (local_18 == 5) {
      DVar7 = GetTickCount();
      if ((double)DAT_100183e0 * 2.5 < (double)(DVar7 - local_14)) {
        FUN_10003483((uint *)s___ASBDCase5__10016370);
        uVar2 = 1;
        goto LAB_100088fb;
      }
      local_14 = GetTickCount();
      local_18 = 0;
    }
    if ((DAT_10015788 == 0) && (iVar6 = FUN_10007fde(local_c,0x50), iVar6 != 0)) {
      uVar2 = 1;
    }
  }
  if (uVar2 != 0) goto LAB_1000875c;
  local_c = local_c - 1;
  goto LAB_1000867d;
LAB_1000875c:
  if (DAT_100158c0 == 0) {
    if ((((DAT_100158b8 != 0) || (uVar2 != 0)) || (DAT_10015788 != 0)) && (uVar2 == 0)) {
      iVar6 = FUN_10007dbe();
      if (iVar6 == 0) {
        FUN_100081de();
        FUN_10003483((uint *)s___ASection2__10016394);
        iVar6 = FUN_10007d69(DAT_100157ca + 1);
        if (iVar6 == 0) {
          local_1c = GetTickCount();
          local_20 = 0;
          for (local_c = (uint)DAT_100157ca; DAT_100157c8 < local_c; local_c = local_c - 1) {
            uVar2 = FUN_100073c2();
            uVar2 = uVar2 | DAT_100158d0;
            if (uVar2 == 0) {
              local_20 = local_20 + 1;
              if (local_20 == 5) {
                DVar7 = GetTickCount();
                if ((double)DAT_10017de4 * 2.5 < (double)(DVar7 - local_1c)) {
                  FUN_10003483((uint *)s___ASBDCase1__100163a4);
                  uVar2 = 1;
                  break;
                }
                local_1c = GetTickCount();
                local_20 = 0;
              }
              if ((DAT_1001578c == 0) && (iVar6 = FUN_10007fde(local_c,0x50), iVar6 != 0)) {
                uVar2 = 1;
              }
            }
            if (uVar2 != 0) break;
          }
        }
        else {
          uVar2 = 0;
        }
      }
      else {
        uVar2 = 1;
      }
    }
  }
  else {
    FUN_10003483((uint *)s___CDDaemon_found__10016380);
  }
LAB_100088fb:
  if (uVar2 != 0) {
    FUN_10003483((uint *)s___ASRBdFound__100163b4);
    _DAT_10015894 = 1;
    FUN_10007bcf();
  }
  if (DAT_1001575c != 0) {
    FUN_10003483((uint *)s___ASFrcEmul__100163c4);
    _DAT_10015894 = 1;
  }
  FUN_1000656e();
  return 0;
}

