/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f3b thunk_FUN_0049b410
 * Signature and identifiers may be inferred. Body: 00402f3b-00402f3f
 * Decompiler message: 
 */

void thunk_FUN_0049b410(char *param_1,int param_2)

{
  undefined4 *puVar1;
  char cVar2;
  undefined4 *puVar3;
  char *pcVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  size_t sVar9;
  undefined4 *puVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  undefined4 *puVar15;
  char *pcVar16;
  undefined4 *puVar17;
  undefined4 uStack_464;
  undefined4 uStack_460;
  int iStack_45c;
  char acStack_458 [80];
  undefined4 uStack_408;
  undefined4 uStack_404;
  char acStack_400 [1024];
  
  DAT_005cce40 = param_2;
  pcVar4 = (char *)thunk_FUN_0042f010(param_1);
  if ((pcVar4 == (char *)0x0) || (iVar5 = __strcmpi(pcVar4,&DAT_004deff0), iVar5 != 0)) {
    DAT_005ccf1c = param_1;
    DAT_005cce4c = 0;
  }
  else {
    uVar12 = 0xffffffff;
    DAT_005cce4c = 1;
    pcVar4 = param_1;
    do {
      pcVar6 = pcVar4;
      if (uVar12 == 0) break;
      uVar12 = uVar12 - 1;
      pcVar6 = pcVar4 + 1;
      cVar2 = *pcVar4;
      pcVar4 = pcVar6;
    } while (cVar2 != '\0');
    uVar12 = ~uVar12;
    pcVar4 = pcVar6 + -uVar12;
    pcVar6 = acStack_400;
    for (uVar13 = uVar12 >> 2; uVar13 != 0; uVar13 = uVar13 - 1) {
      *(undefined4 *)pcVar6 = *(undefined4 *)pcVar4;
      pcVar4 = pcVar4 + 4;
      pcVar6 = pcVar6 + 4;
    }
    for (uVar12 = uVar12 & 3; uVar12 != 0; uVar12 = uVar12 - 1) {
      *pcVar6 = *pcVar4;
      pcVar4 = pcVar4 + 1;
      pcVar6 = pcVar6 + 1;
    }
    pcVar4 = acStack_400;
    DAT_005cce48 = 0;
    DAT_005ccf30 = 0;
    DAT_005cce50 = (undefined4 *)0x0;
    if (acStack_400[0] != '\0') {
      while( true ) {
        pcVar6 = _strchr(pcVar4,0x2c);
        if (pcVar6 != (char *)0x0) {
          *pcVar6 = '\0';
        }
        pcVar4 = (char *)thunk_FUN_0042ef00(pcVar4);
        if (*pcVar4 == '\0') break;
        if (0xf < DAT_005ccf34) {
          thunk_FUN_0042ec60(s_Too_many_data_packages_in_kao_in_004defc0);
        }
        iVar5 = DAT_005ccf34 * 0xc;
        puVar1 = &DAT_005cce58 + DAT_005ccf34 * 3;
        uVar12 = 0xffffffff;
        pcVar7 = pcVar4;
        do {
          if (uVar12 == 0) break;
          uVar12 = uVar12 - 1;
          cVar2 = *pcVar7;
          pcVar7 = pcVar7 + 1;
        } while (cVar2 != '\0');
        uVar12 = ~uVar12;
        sVar9 = 1;
        if (uVar12 != 0) {
          sVar9 = uVar12;
        }
        DAT_005ccf34 = DAT_005ccf34 + 1;
        pcVar7 = _malloc(sVar9);
        if (pcVar7 == (char *)0x0) {
          thunk_FUN_0042ec60(s__s__i___memory_allocation_error__004deb94,
                             s_C__Tate_Tatuator_denis_asrc_safe_004def8c,0x1a8,uVar12);
        }
        if (DAT_005cce40 != 0) {
          if (DAT_005ccf38 != 0) {
            thunk_FUN_0042ec60(s_Too_many_allocations__increase_M_004deb5c);
          }
          uVar13 = DAT_005ccf38;
          iVar8 = DAT_005ccf38 * 4;
          DAT_005ccf38 = DAT_005ccf38 + 1;
          (&DAT_005ccf20)[iVar8] = pcVar7;
          (&DAT_005ccf24)[uVar13 * 4] = uVar12;
          (&DAT_005ccf28)[uVar13 * 4] = 0x1a8;
          (&DAT_005ccf2c)[uVar13 * 4] = s_C__Tate_Tatuator_denis_asrc_safe_004def8c;
          DAT_005cce44 = DAT_005cce44 + uVar12;
          if (DAT_005ccf18 < DAT_005cce44) {
            DAT_005ccf18 = DAT_005cce44;
          }
        }
        uVar12 = 0xffffffff;
        do {
          pcVar16 = pcVar4;
          if (uVar12 == 0) break;
          uVar12 = uVar12 - 1;
          pcVar16 = pcVar4 + 1;
          cVar2 = *pcVar4;
          pcVar4 = pcVar16;
        } while (cVar2 != '\0');
        uVar12 = ~uVar12;
        pcVar4 = pcVar16 + -uVar12;
        pcVar16 = pcVar7;
        for (uVar13 = uVar12 >> 2; uVar13 != 0; uVar13 = uVar13 - 1) {
          *(undefined4 *)pcVar16 = *(undefined4 *)pcVar4;
          pcVar4 = pcVar4 + 4;
          pcVar16 = pcVar16 + 4;
        }
        for (uVar12 = uVar12 & 3; uVar12 != 0; uVar12 = uVar12 - 1) {
          *pcVar16 = *pcVar4;
          pcVar4 = pcVar4 + 1;
          pcVar16 = pcVar16 + 1;
        }
        *puVar1 = pcVar7;
        iVar8 = FUN_004b4199(pcVar7,&DAT_004d30f8);
        if (iVar8 == 0) {
          thunk_FUN_0042ec60(s_Cannot_open_game_data_package____004def60,*puVar1);
        }
        FUN_004b443a(iVar8,0xfffffff4,2);
        FUN_004b53bc(&uStack_464,1,0xc,iVar8);
        *(undefined4 *)(iVar5 + 0x5cce60) = uStack_464;
        *(undefined4 *)(iVar5 + 0x5cce5c) = uStack_460;
        if ((iStack_45c != 0x4d463854) || (*(int *)(iVar5 + 0x5cce60) == 0)) {
          thunk_FUN_0042ec60(s_Data_pack___s__invalid__004def44,param_1);
        }
        uVar12 = *(int *)(iVar5 + 0x5cce60) + DAT_005ccf30;
        puVar10 = DAT_005cce50;
        if (DAT_005cce48 < uVar12) {
          uVar13 = uVar12 * 100;
          sVar9 = 1;
          if (uVar13 != 0) {
            sVar9 = uVar13;
          }
          DAT_005cce48 = uVar12;
          puVar10 = _malloc(sVar9);
          if (puVar10 == (undefined4 *)0x0) {
            thunk_FUN_0042ec60(s__s__i___memory_allocation_error__004deb94,
                               s_C__Tate_Tatuator_denis_asrc_safe_004def8c,0x1b6,uVar13);
          }
          if (DAT_005cce40 != 0) {
            if (DAT_005ccf38 != 0) {
              thunk_FUN_0042ec60(s_Too_many_allocations__increase_M_004deb5c);
            }
            uVar12 = DAT_005ccf38;
            iVar14 = DAT_005ccf38 * 4;
            DAT_005ccf38 = DAT_005ccf38 + 1;
            (&DAT_005ccf20)[iVar14] = puVar10;
            (&DAT_005ccf24)[uVar12 * 4] = uVar13;
            (&DAT_005ccf28)[uVar12 * 4] = 0x1b6;
            (&DAT_005ccf2c)[uVar12 * 4] = s_C__Tate_Tatuator_denis_asrc_safe_004def8c;
            DAT_005cce44 = DAT_005cce44 + uVar13;
            if (DAT_005ccf18 < DAT_005cce44) {
              DAT_005ccf18 = DAT_005cce44;
            }
          }
          puVar15 = puVar10;
          for (uVar13 = uVar13 >> 2; uVar13 != 0; uVar13 = uVar13 - 1) {
            *puVar15 = 0;
            puVar15 = puVar15 + 1;
          }
          for (iVar14 = 0; iVar14 != 0; iVar14 = iVar14 + -1) {
            *(undefined1 *)puVar15 = 0;
            puVar15 = (undefined4 *)((int)puVar15 + 1);
          }
          if (DAT_005cce50 != (undefined4 *)0x0) {
            puVar15 = DAT_005cce50;
            puVar17 = puVar10;
            for (uVar12 = DAT_005ccf30 * 0x19 & 0x3fffffff; uVar12 != 0; uVar12 = uVar12 - 1) {
              *puVar17 = *puVar15;
              puVar15 = puVar15 + 1;
              puVar17 = puVar17 + 1;
            }
            for (iVar14 = 0; puVar3 = DAT_005cce50, iVar14 != 0; iVar14 = iVar14 + -1) {
              *(undefined1 *)puVar17 = *(undefined1 *)puVar15;
              puVar15 = (undefined4 *)((int)puVar15 + 1);
              puVar17 = (undefined4 *)((int)puVar17 + 1);
            }
            if (DAT_005cce50 == (undefined4 *)0x0) {
              thunk_FUN_0042ec60(s__s__i___cannot_free_null_pointer_004dec08,
                                 s_C__Tate_Tatuator_denis_asrc_safe_004def8c,0x1b9);
            }
            if (DAT_005cce40 != 0) {
              uVar12 = 0;
              if (DAT_005ccf38 != 0) {
                puVar15 = &DAT_005ccf20;
                do {
                  if ((undefined4 *)*puVar15 == puVar3) break;
                  uVar12 = uVar12 + 1;
                  puVar15 = puVar15 + 4;
                } while (uVar12 < DAT_005ccf38);
              }
              uVar13 = DAT_005ccf38;
              if (uVar12 == DAT_005ccf38) {
                thunk_FUN_0042ec60(s__s__i___cannot_free_memory__not_i_004debc8,
                                   s_C__Tate_Tatuator_denis_asrc_safe_004def8c,0x1b9);
                uVar13 = DAT_005ccf38;
              }
              DAT_005cce44 = DAT_005cce44 - (&DAT_005ccf24)[uVar12 * 4];
              DAT_005ccf38 = uVar13 - 1;
              (&DAT_005ccf20)[uVar12 * 4] = *(undefined4 *)(&DAT_005ccf10 + uVar13 * 0x10);
              (&DAT_005ccf24)[uVar12 * 4] = *(undefined4 *)(&DAT_005ccf14 + uVar13 * 0x10);
              (&DAT_005ccf28)[uVar12 * 4] = (&DAT_005ccf18)[uVar13 * 4];
              (&DAT_005ccf2c)[uVar12 * 4] = (&DAT_005ccf1c)[uVar13 * 4];
            }
            FUN_004b5353(puVar3);
          }
        }
        DAT_005cce50 = puVar10;
        FUN_004b443a(iVar8,*(int *)(iVar5 + 0x5cce60) * -0x58 + -0xc,2);
        uVar12 = 0;
        if (*(int *)(iVar5 + 0x5cce60) != 0) {
          do {
            FUN_004b53bc(acStack_458,0x58,1,iVar8);
            uVar13 = 0;
            if (DAT_005ccf30 != 0) {
              iVar14 = 0;
              do {
                iVar11 = FUN_004c0fb0(acStack_458,(undefined1 *)(iVar14 + (int)DAT_005cce50),0x50);
                if (iVar11 == 0) {
                  pcVar4 = (char *)(DAT_005cce50 + uVar13 * 0x19);
                  if (pcVar4 != (char *)0x0) goto LAB_0049b8a3;
                  break;
                }
                uVar13 = uVar13 + 1;
                iVar14 = iVar14 + 100;
              } while (uVar13 < DAT_005ccf30);
            }
            pcVar4 = (char *)(DAT_005cce50 + DAT_005ccf30 * 0x19);
            DAT_005ccf30 = DAT_005ccf30 + 1;
LAB_0049b8a3:
            _strncpy(pcVar4,acStack_458,0x50);
            *(undefined4 *)(pcVar4 + 0x58) = uStack_408;
            *(undefined4 *)(pcVar4 + 0x5c) = uStack_404;
            *(undefined4 **)(pcVar4 + 0x60) = puVar1;
            uVar12 = uVar12 + 1;
          } while (uVar12 < *(uint *)(iVar5 + 0x5cce60));
        }
        FUN_004b40cc(iVar8);
        if (pcVar6 == (char *)0x0) {
          return;
        }
        pcVar4 = pcVar6 + 1;
        if (pcVar6[1] == '\0') {
          return;
        }
      }
    }
  }
  return;
}

