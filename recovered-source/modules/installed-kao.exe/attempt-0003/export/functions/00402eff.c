/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402eff thunk_FUN_0045e160
 * Signature and identifiers may be inferred. Body: 00402eff-00402f03
 * Decompiler message: 
 */

void thunk_FUN_0045e160(undefined4 param_1)

{
  byte bVar1;
  undefined2 uVar2;
  char cVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  int iVar7;
  byte *pbVar8;
  byte *pbVar9;
  int iVar10;
  undefined4 uVar11;
  uint uVar12;
  uint uVar13;
  char *pcVar14;
  byte *pbVar15;
  undefined **ppuVar16;
  byte *pbVar17;
  undefined4 *puVar18;
  undefined4 *puVar19;
  bool bVar20;
  float10 fVar21;
  undefined1 auStack_440 [24];
  char *pcStack_428;
  char *pcStack_424;
  char *pcStack_420;
  char *pcStack_41c;
  char *pcStack_418;
  char *pcStack_414;
  char *pcStack_410;
  char acStack_40c [6];
  undefined1 auStack_406 [5];
  undefined1 auStack_401 [1013];
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uVar13 = DAT_00565a9c;
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c530b;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  if (0 < (int)DAT_00565a9c) {
    puVar19 = &DAT_00566bcc;
    ExceptionList = &pvStack_c;
    for (uVar12 = DAT_00565a9c >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
      *puVar19 = 0xffffffff;
      puVar19 = puVar19 + 1;
    }
    for (uVar12 = uVar13 & 3; uVar12 != 0; uVar12 = uVar12 - 1) {
      *(undefined1 *)puVar19 = 0xff;
      puVar19 = (undefined4 *)((int)puVar19 + 1);
    }
  }
  iVar4 = 0;
  if (0 < (int)uVar13) {
    puVar19 = &DAT_0056624c;
    do {
      uVar2 = CONCAT11((char)iVar4,(char)iVar4);
      uVar11 = CONCAT22(uVar2,uVar2);
      iVar4 = iVar4 + 1;
      *puVar19 = uVar11;
      puVar19[1] = uVar11;
      puVar19[2] = uVar11;
      puVar19[3] = uVar11;
      puVar19 = puVar19 + 4;
    } while (iVar4 < (int)uVar13);
  }
  DAT_00565a68 = 0;
  DAT_00566248 = 0;
  thunk_FUN_004a4870(param_1,0,1);
  uStack_4 = 0;
  cVar3 = thunk_FUN_004a4b30(acStack_40c,0x400);
  uVar13 = DAT_00565a9c;
  do {
    DAT_00565a9c = uVar13;
    if (cVar3 == '\0') {
      iVar4 = 0;
      if (0 < (int)uVar13) {
        puVar19 = &DAT_00565ad4;
        do {
          if ((-1 < *(char *)((int)&DAT_00566bcc + iVar4)) &&
             (-1 < *(char *)((int)&DAT_00566bcc + (int)*(char *)((int)&DAT_00566bcc + iVar4)))) {
            thunk_FUN_0042ec60(s_ANIMDEF__alias_of_anim___s__to_a_004dae4c,*puVar19);
            uVar13 = DAT_00565a9c;
          }
          iVar4 = iVar4 + 1;
          puVar19 = puVar19 + 1;
        } while (iVar4 < (int)uVar13);
      }
      iVar4 = 0;
      if (0 < (int)uVar13) {
        do {
          if (*(char *)((int)&DAT_00566bcc + iVar4) < '\0') {
            *(char *)((int)&DAT_00566bcc + iVar4) = (char)iVar4;
          }
          iVar4 = iVar4 + 1;
        } while (iVar4 < (int)uVar13);
      }
      uStack_4 = 0xffffffff;
      thunk_FUN_004a4a00();
      ExceptionList = pvStack_c;
      return;
    }
    pcVar14 = acStack_40c;
    iVar4 = FUN_004c0fb0(acStack_40c,s_alias_004db028,6);
    if (iVar4 == 0) {
      pcVar5 = (char *)thunk_FUN_0042ef00(auStack_406);
      cVar3 = *pcVar5;
      pcVar14 = pcVar5;
      while ((cVar3 != '\0' && (iVar4 = FUN_004b3395(*pcVar14), iVar4 == 0))) {
        cVar3 = pcVar14[1];
        pcVar14 = pcVar14 + 1;
      }
      if (*pcVar14 == '\0') {
        thunk_FUN_004a4a50(auStack_440,s_parse_error__004db018);
      }
      *pcVar14 = '\0';
      pcVar6 = (char *)thunk_FUN_0042ef00(pcVar14 + 1);
      cVar3 = *pcVar6;
      pcVar14 = pcVar6;
      while ((cVar3 != '\0' && (iVar4 = FUN_004b3395(*pcVar14), iVar4 == 0))) {
        cVar3 = pcVar14[1];
        pcVar14 = pcVar14 + 1;
      }
      iVar4 = FUN_004b3395(*pcVar14);
      if (iVar4 != 0) {
        thunk_FUN_004a4a50(auStack_440,s_parse_error__004db018);
      }
      iVar4 = thunk_FUN_00413e50(&DAT_005660d0,pcVar5);
      iVar7 = thunk_FUN_00413e50(&DAT_005660d0,pcVar6);
      if (iVar4 < 0) {
        thunk_FUN_004a4a50(auStack_440,s_anim___s__not_found__004daffc,pcVar5);
      }
      if (iVar7 < 0) {
        thunk_FUN_004a4a50(auStack_440,s_anim___s__not_found__004daffc,pcVar6);
      }
      if (iVar4 == iVar7) {
        thunk_FUN_004a4a50(auStack_440,s_alias_to_self__004dafe8,pcVar6);
      }
      *(char *)((int)&DAT_00566bcc + iVar4) = (char)iVar7;
    }
    else {
      iVar4 = FUN_004c0fb0(acStack_40c,s_flooralias_004dafd8,0xb);
      if (iVar4 == 0) {
        pcVar14 = (char *)thunk_FUN_0042ef00(auStack_401);
        cVar3 = *pcVar14;
        pcStack_428 = pcVar14;
        while ((cVar3 != '\0' && (iVar4 = FUN_004b3395(*pcVar14), iVar4 == 0))) {
          cVar3 = pcVar14[1];
          pcVar14 = pcVar14 + 1;
        }
        if (*pcVar14 == '\0') {
          thunk_FUN_004a4a50(auStack_440,s_parse_error__004db018);
        }
        *pcVar14 = '\0';
        pbVar8 = (byte *)thunk_FUN_0042ef00(pcVar14 + 1);
        bVar1 = *pbVar8;
        pbVar17 = pbVar8;
        while ((bVar1 != 0 && (iVar4 = FUN_004b3395(*pbVar17), iVar4 == 0))) {
          bVar1 = pbVar17[1];
          pbVar17 = pbVar17 + 1;
        }
        pbVar15 = &DAT_00522c90;
        pbVar9 = pbVar17;
        do {
          bVar1 = *pbVar9;
          bVar20 = bVar1 < *pbVar15;
          if (bVar1 != *pbVar15) {
LAB_0045e3fd:
            iVar4 = (1 - (uint)bVar20) - (uint)(bVar20 != 0);
            goto LAB_0045e402;
          }
          if (bVar1 == 0) break;
          bVar1 = pbVar9[1];
          bVar20 = bVar1 < pbVar15[1];
          if (bVar1 != pbVar15[1]) goto LAB_0045e3fd;
          pbVar9 = pbVar9 + 2;
          pbVar15 = pbVar15 + 2;
        } while (bVar1 != 0);
        iVar4 = 0;
LAB_0045e402:
        if (iVar4 == 0) {
          thunk_FUN_004a4a50(auStack_440,s_parse_error__004db018);
        }
        *pbVar17 = 0;
        pcVar5 = (char *)thunk_FUN_0042ef00(pbVar17 + 1);
        cVar3 = *pcVar5;
        pcVar14 = pcVar5;
        while ((cVar3 != '\0' && (iVar4 = FUN_004b3395(*pcVar14), iVar4 == 0))) {
          cVar3 = pcVar14[1];
          pcVar14 = pcVar14 + 1;
        }
        iVar4 = FUN_004b3395(*pcVar14);
        if (iVar4 != 0) {
          thunk_FUN_004a4a50(auStack_440,s_parse_error__004db018);
        }
        iVar4 = thunk_FUN_00413e50(&DAT_005660d0,pbVar8);
        iVar7 = thunk_FUN_00413e50(&DAT_005660d0,pcVar5);
        iVar10 = FUN_004b31fd(pcStack_428);
        if (iVar4 < 0) {
          thunk_FUN_004a4a50(auStack_440,s_anim___s__not_found__004daffc,pbVar8);
        }
        if (iVar7 < 0) {
          thunk_FUN_004a4a50(auStack_440,s_anim___s__not_found__004daffc,pcVar5);
        }
        if (iVar4 == iVar7) {
          thunk_FUN_004a4a50(auStack_440,s_alias_to_self__004dafe8,pcVar5);
        }
        if ((iVar10 < 1) || (0xf < iVar10)) {
          thunk_FUN_004a4a50(auStack_440,s_invalid_floor_number__004dafbc);
        }
        *(char *)((int)&DAT_00566bcc + iVar4) = (char)iVar7;
        *(char *)((int)&DAT_0056624c + iVar10 + iVar7 * 0x10) = (char)iVar4;
      }
      else {
        pcVar5 = _strchr(acStack_40c,0x3d);
        if (pcVar5 == (char *)0x0) {
          iVar4 = DAT_00565a68;
          if (DAT_00565a68 == 0x400) {
            thunk_FUN_0042ec60(s_Too_many_anim_defs__004daf60);
            iVar4 = DAT_00565a68;
          }
          DAT_00565a68 = iVar4 + 1;
          puVar19 = &DAT_00569c98 + iVar4 * 0xf;
          pcStack_428 = (char *)0x0;
          puVar18 = puVar19;
          for (iVar7 = 0xf; iVar7 != 0; iVar7 = iVar7 + -1) {
            *puVar18 = 0;
            puVar18 = puVar18 + 1;
          }
          do {
            pcVar5 = pcStack_428;
            if (pcStack_428 != (char *)0xb) {
              pcVar6 = _strchr(pcVar14,0x2c);
              pcStack_41c = pcVar6;
              if (pcVar6 == (char *)0x0) {
                thunk_FUN_004a4a50(auStack_440,s_parse_error__004db018);
              }
              *pcVar6 = '\0';
            }
            pcVar14 = (char *)thunk_FUN_0042ef00(pcVar14);
            if (pcVar14 == (char *)0x0) {
              thunk_FUN_004a4a50(auStack_440,s_empty_token__004daf50);
            }
            switch(pcVar5) {
            case (char *)0x0:
              uVar11 = thunk_FUN_0042ef00(pcVar14,0x3cb,s_C__Tate_Tatuator_denis_asrc_nin__004daf78)
              ;
              uVar11 = thunk_FUN_0049a270(uVar11);
              *puVar19 = uVar11;
              break;
            case (char *)0x1:
              iVar7 = __strcmpi(pcVar14,&DAT_004cd790);
              if (iVar7 == 0) {
                (&DAT_00569c9c)[iVar4 * 0xf] = 0xffffffff;
              }
              else {
                iVar7 = __strcmpi(pcVar14,&DAT_004daf4c);
                if (iVar7 == 0) {
                  (&DAT_00569c9c)[iVar4 * 0xf] = 0xfffffffe;
                }
                else {
                  iVar7 = __strcmpi(pcVar14,&DAT_004daf48);
                  if (iVar7 == 0) {
                    (&DAT_00569c9c)[iVar4 * 0xf] = 0xfffffffd;
                  }
                  else {
                    iVar7 = FUN_004b50f5(pcVar14,&pcStack_414,10);
                    if (*pcStack_414 != '\0') {
                      thunk_FUN_004a4a50(auStack_440,s_error_parsing_integer_number__004dae28);
                    }
                    if (iVar7 < 0) {
                      thunk_FUN_004a4a50(auStack_440,s_value__s_too_small__min_value____004dadfc,
                                         pcVar14,0);
                    }
                    (&DAT_00569c9c)[iVar4 * 0xf] = iVar7;
                  }
                }
              }
              break;
            case (char *)0x2:
              uVar11 = thunk_FUN_0042ef00(pcVar14,0x3d8,s_C__Tate_Tatuator_denis_asrc_nin__004daf78)
              ;
              uVar11 = thunk_FUN_0049a270(uVar11);
              (&DAT_00569ca0)[iVar4 * 0xf] = uVar11;
              break;
            case (char *)0x3:
              iVar7 = FUN_004b50f5(pcVar14,&pcStack_420,10);
              if (*pcStack_420 != '\0') {
                thunk_FUN_004a4a50(auStack_440,s_error_parsing_integer_number__004dae28);
              }
              if (iVar7 < 0) {
                thunk_FUN_004a4a50(auStack_440,s_value__s_too_small__min_value____004dadfc,pcVar14,0
                                  );
              }
              (&DAT_00569ca4)[iVar4 * 0xf] = iVar7;
              break;
            case (char *)0x4:
              iVar7 = FUN_004b50f5(pcVar14,&pcStack_418,10);
              if (*pcStack_418 != '\0') {
                thunk_FUN_004a4a50(auStack_440,s_error_parsing_integer_number__004dae28);
              }
              if (iVar7 < -1) {
                thunk_FUN_004a4a50(auStack_440,s_value__s_too_small__min_value____004dadfc,pcVar14,
                                   0xffffffff);
              }
              (&DAT_00569ca8)[iVar4 * 0xf] = iVar7;
              break;
            case (char *)0x5:
              do {
                pcStack_424 = _strchr(pcVar14,0x26);
                if (pcStack_424 == (char *)0x0) {
                  uVar13 = 0xffffffff;
                  pcVar5 = pcVar14;
                  do {
                    if (uVar13 == 0) break;
                    uVar13 = uVar13 - 1;
                    cVar3 = *pcVar5;
                    pcVar5 = pcVar5 + 1;
                  } while (cVar3 != '\0');
                  pcStack_424 = pcVar14 + (~uVar13 - 2);
                }
                else {
                  *pcStack_424 = '\0';
                }
                pcVar14 = (char *)thunk_FUN_0042ef00(pcVar14);
                cVar3 = *pcVar14;
                if (cVar3 == '!') {
                  pcVar14 = pcVar14 + 1;
                }
                iVar7 = 0;
                ppuVar16 = &PTR_DAT_004dab08;
                do {
                  iVar10 = __strcmpi(*ppuVar16,pcVar14);
                  if (iVar10 == 0) break;
                  ppuVar16 = ppuVar16 + 2;
                  iVar7 = iVar7 + 1;
                } while (ppuVar16 < &PTR_s_denis_wait___N_A_004dac10);
                if (iVar7 == 0x21) {
                  thunk_FUN_004a4a50(auStack_440,s_event_cnot_found__004daf30);
                }
                if (cVar3 != '!') {
                  (&DAT_00569cac)[iVar4 * 0xf] =
                       (&DAT_00569cac)[iVar4 * 0xf] | *(uint *)(iVar7 * 8 + 0x4dab0c);
                }
                else {
                  (&DAT_00569cb0)[iVar4 * 0xf] =
                       (&DAT_00569cb0)[iVar4 * 0xf] | *(uint *)(iVar7 * 8 + 0x4dab0c);
                }
                pcVar14 = pcStack_424 + 1;
                pcVar5 = pcStack_428;
              } while (pcStack_424[1] != '\0');
              break;
            case (char *)0x6:
              uVar11 = thunk_FUN_0042ef00(pcVar14);
              fVar21 = (float10)FUN_004b4710(uVar11);
              (&DAT_00569cc4)[iVar4 * 0xf] = (float)fVar21;
              break;
            case (char *)0x7:
              uVar11 = thunk_FUN_0042ef00(pcVar14);
              fVar21 = (float10)FUN_004b4710(uVar11);
              (&DAT_00569cbc)[iVar4 * 0xf] = (float)fVar21;
              break;
            case (char *)0x8:
              uVar11 = thunk_FUN_0042ef00(pcVar14);
              fVar21 = (float10)FUN_004b4710(uVar11);
              (&DAT_00569cc0)[iVar4 * 0xf] = (float)fVar21;
              break;
            case (char *)0x9:
              uVar11 = thunk_FUN_0042ef00(pcVar14);
              fVar21 = (float10)FUN_004b4710(uVar11);
              (&DAT_00569cc8)[iVar4 * 0xf] = (float)fVar21;
              break;
            case (char *)0xa:
              uVar11 = thunk_FUN_0042ef00(pcVar14);
              fVar21 = (float10)FUN_004b4710(uVar11);
              (&DAT_00569ccc)[iVar4 * 0xf] = (float)fVar21;
              break;
            case (char *)0xb:
              iVar7 = FUN_004b50f5(pcVar14,&pcStack_410,10);
              if (*pcStack_410 != '\0') {
                thunk_FUN_004a4a50(auStack_440,s_error_parsing_integer_number__004dae28);
              }
              if (iVar7 < 0) {
                thunk_FUN_004a4a50(auStack_440,s_value__s_too_small__min_value____004dadfc,pcVar14,0
                                  );
              }
              (&DAT_00569cd0)[iVar4 * 0xf] = iVar7;
            }
            pcStack_428 = pcVar5 + 1;
            pcVar14 = pcStack_41c + 1;
          } while ((int)pcStack_428 < 0xc);
          iVar7 = __strcmpi((char *)*puVar19,&DAT_004cd790);
          if (iVar7 == 0) {
            (&DAT_00569cb4)[iVar4 * 0xf] = 0xffffffff;
          }
          else {
            iVar7 = thunk_FUN_00413e50(&DAT_005660d0,*puVar19);
            (&DAT_00569cb4)[iVar4 * 0xf] = iVar7;
            if (iVar7 < 0) {
              thunk_FUN_004a4a50(auStack_440,s_src_mtn___s__not_found__004daf14,*puVar19);
            }
          }
          iVar7 = thunk_FUN_00413e50(&DAT_005660d0,(&DAT_00569ca0)[iVar4 * 0xf]);
          (&DAT_00569cb8)[iVar4 * 0xf] = iVar7;
          if (iVar7 < 0) {
            thunk_FUN_004a4a50(auStack_440,s_dst_mtn___s__not_found__004daef8,
                               (&DAT_00569ca0)[iVar4 * 0xf]);
          }
          iVar7 = (&DAT_00569c9c)[iVar4 * 0xf];
          iVar10 = (&DAT_00565d5c)[(&DAT_00569cb4)[iVar4 * 0xf]];
          if (iVar7 == -2) {
            (&DAT_00569c9c)[iVar4 * 0xf] = iVar10 + -1;
          }
          else if (((iVar7 != -3) && (iVar7 != -1)) && ((iVar7 < 0 || (iVar10 <= iVar7)))) {
            thunk_FUN_004a4a50(auStack_440,s_src_frm_no__i__mtn___s___out_of_r_004daebc,iVar7,
                               *puVar19,iVar10 + -1);
          }
          iVar7 = (&DAT_00569ca4)[iVar4 * 0xf];
          if ((iVar7 < 0) || ((int)(&DAT_00565d5c)[(&DAT_00569cb8)[iVar4 * 0xf]] <= iVar7)) {
            thunk_FUN_004a4a50(auStack_440,s_dst_frm_no__i__mtn___s___out_of_r_004dae84,iVar7,
                               (&DAT_00569ca0)[iVar4 * 0xf],
                               (&DAT_00565d5c)[(&DAT_00569cb8)[iVar4 * 0xf]] + -1);
          }
        }
        else {
          *pcVar5 = '\0';
          iVar4 = DAT_00566248;
          if (DAT_00566248 == 0x400) {
            thunk_FUN_0042ec60(s_Too_many_symbols__004dafa4);
            iVar4 = DAT_00566248;
          }
          DAT_00566248 = iVar4 + 1;
          (&DAT_00566c80)[iVar4 * 3] = 0;
          (&DAT_00566c84)[iVar4 * 3] = 0;
          (&DAT_00566c88)[iVar4 * 3] = 0;
          uVar11 = thunk_FUN_0042ef00(acStack_40c,0x3b4,s_C__Tate_Tatuator_denis_asrc_nin__004daf78)
          ;
          uVar11 = thunk_FUN_0049a270(uVar11);
          (&DAT_00566c80)[iVar4 * 3] = uVar11;
          uVar11 = thunk_FUN_0042ef00(pcVar5 + 1,0x3b5,s_C__Tate_Tatuator_denis_asrc_nin__004daf78);
          uVar11 = thunk_FUN_0049a270(uVar11);
          (&DAT_00566c84)[iVar4 * 3] = uVar11;
          (&DAT_00566c88)[iVar4 * 3] = 0;
        }
      }
    }
    cVar3 = thunk_FUN_004a4b30(acStack_40c,0x400);
    uVar13 = DAT_00565a9c;
  } while( true );
}

