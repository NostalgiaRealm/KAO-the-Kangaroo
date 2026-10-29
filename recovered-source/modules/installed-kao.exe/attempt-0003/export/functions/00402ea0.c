/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402ea0 thunk_FUN_0044aad0
 * Signature and identifiers may be inferred. Body: 00402ea0-00402ea4
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_0044aad0(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  char *pcVar9;
  char *pcVar10;
  int iVar11;
  bool bVar12;
  float10 fVar13;
  undefined1 auStack_400 [1024];
  
  bVar12 = DAT_00557d38 != 0;
  if (DAT_00557d38 == 7) {
    iVar2 = thunk_FUN_0041b7a0();
    if (iVar2 != 0) {
      DAT_005581ec = 1;
    }
    DAT_00578d84 = 0;
    if (DAT_00578d54 == 0) {
      DAT_0056600c = DAT_0056600c + -1;
    }
    uVar3 = thunk_FUN_0041b7a0(DAT_00635790,DAT_0063578c);
    thunk_FUN_004b0880(uVar3);
    if (DAT_00578d54 == 0) {
      DAT_0056600c = DAT_0056600c + 1;
    }
    if (0 < DAT_0056600c) {
      if (DAT_00578d54 == 0) {
        DAT_0056600c = DAT_0056600c + -1;
      }
LAB_0044ab72:
      DAT_00557d38 = 0;
      if (DAT_00523660 == 0) {
        thunk_FUN_00443340();
      }
      else {
        thunk_FUN_00443340();
        thunk_FUN_0041bc60(1);
      }
      uVar3 = thunk_FUN_0041b7a0(DAT_00635790,DAT_0063578c,1);
      thunk_FUN_004b06b0(uVar3);
      thunk_FUN_00453f40(0);
      if (DAT_0055a0c8 != 0) {
        thunk_FUN_00457ad0(0x7d,0);
      }
      thunk_FUN_0045d2a0();
      goto LAB_0044abd1;
    }
    if (DAT_00578d54 != 0) goto LAB_0044ab72;
    thunk_FUN_004af7f0(0);
    DAT_00557d38 = 6;
  }
  else {
LAB_0044abd1:
    if (DAT_00557d38 == 0xe) {
      if (DAT_005581ac != 0) goto LAB_0044b1e9;
      thunk_FUN_004b0880(0,DAT_00635790,DAT_0063578c);
      thunk_FUN_004b0cf0(DAT_0055819c);
      thunk_FUN_004b18e0();
      thunk_FUN_004af0e0(0);
      thunk_FUN_0045a1c0(&PTR_s__Continue__004d88d0,thunk_FUN_00449b50,0,0xffffffff,0);
      DAT_00632cb4 = DAT_00632cb4 | 4;
      DAT_00557d38 = 0;
      DAT_006473cc = 2;
      thunk_FUN_0049fde0();
      thunk_FUN_004a4d50();
      if (DAT_004da468 != 0x65) {
        DAT_004da468 = 0x65;
        thunk_FUN_0045d210(0x65);
        thunk_FUN_0045d2a0();
      }
    }
    uVar3 = DAT_004daad0;
    if (DAT_00557d38 == 0xc) {
      if (DAT_005581b0 != 0) goto LAB_0044b1e9;
      thunk_FUN_004b0880(0,DAT_00635790,DAT_0063578c);
      thunk_FUN_0041b4c0(&DAT_0055a888);
      _DAT_0054c068 = thunk_FUN_004b0ad0(DAT_0055819c,1);
      thunk_FUN_0044a7f0(&DAT_00557d08,0,&DAT_00557d08);
      DAT_00557d38 = 0;
      thunk_FUN_00453db0(0xff000000);
      thunk_FUN_00453f40(0);
      DAT_00558194 = 0;
      thunk_FUN_0041b9a0(0);
      thunk_FUN_004b06b0(1,DAT_00635790,DAT_0063578c,1);
      thunk_FUN_0046d8b0();
      DAT_004daad0 = uVar3;
      if (DAT_0055a0c8 != 0) {
        thunk_FUN_00457ad0(0x7d,0);
      }
      DAT_005581ec = 0;
    }
    uVar3 = DAT_004daad0;
    DAT_004daad0 = uVar3;
    if (DAT_00557d38 == 0xd) {
      if (DAT_005581b0 != 0) goto LAB_0044b1e9;
      thunk_FUN_004b0880(1,DAT_00635790,DAT_0063578c);
      uVar4 = thunk_FUN_0041b7c0();
      thunk_FUN_0044a7f0(uVar4,0,uVar4);
      thunk_FUN_0041b7e0();
      thunk_FUN_004b06b0(0,DAT_00635790,DAT_0063578c,DAT_005581ec);
      thunk_FUN_004485b0();
      DAT_00557d38 = 0;
      thunk_FUN_00453db0(0xff000000);
      thunk_FUN_00453f40(0);
      DAT_00558194 = 0;
      DAT_004daad0 = uVar3;
      if (DAT_0055a0c8 != 0) {
        thunk_FUN_00457ad0(0x7d,0);
      }
    }
    iVar2 = DAT_0055819c;
    if (DAT_00557d38 == 1) {
      if (DAT_005581ac != 0) goto LAB_0044b1e9;
      uVar7 = 0xffffffff;
      pcVar9 = (char *)(&DAT_00557760)[DAT_0055819c];
      do {
        pcVar10 = pcVar9;
        if (uVar7 == 0) break;
        uVar7 = uVar7 - 1;
        pcVar10 = pcVar9 + 1;
        cVar1 = *pcVar9;
        pcVar9 = pcVar10;
      } while (cVar1 != '\0');
      uVar7 = ~uVar7;
      pcVar9 = pcVar10 + -uVar7;
      pcVar10 = (char *)&DAT_00557cd4;
      for (uVar8 = uVar7 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
        *(undefined4 *)pcVar10 = *(undefined4 *)pcVar9;
        pcVar9 = pcVar9 + 4;
        pcVar10 = pcVar10 + 4;
      }
      for (uVar7 = uVar7 & 3; uVar7 != 0; uVar7 = uVar7 - 1) {
        *pcVar10 = *pcVar9;
        pcVar9 = pcVar9 + 1;
        pcVar10 = pcVar10 + 1;
      }
      _DAT_0054c068 = thunk_FUN_004b0ad0(iVar2,0);
      thunk_FUN_0044a7f0(&DAT_00557cd4,0,&DAT_00557cd4);
      DAT_00632cb4 = 0;
      thunk_FUN_004a4dc0();
      DAT_00557d38 = 0;
      thunk_FUN_00453db0(0xff000000);
      thunk_FUN_00453f40(0);
      DAT_00558194 = 0;
      thunk_FUN_0041b9a0(0);
      thunk_FUN_004b0b60(DAT_0055819c);
      uVar3 = thunk_FUN_0041b7a0(DAT_00635790,DAT_0063578c,1);
      thunk_FUN_004b06b0(uVar3);
      thunk_FUN_0046d8b0();
      DAT_00632cb4 = 0;
      if (DAT_0055a0c8 != 0) {
        thunk_FUN_00457ad0(0x7d,0);
      }
    }
    if (DAT_00557d38 == 0x10) {
      if (DAT_005581ac != 0) goto LAB_0044b1e9;
      uVar7 = 0xffffffff;
      pcVar9 = s_movies_outro_004d3178;
      do {
        pcVar10 = pcVar9;
        if (uVar7 == 0) break;
        uVar7 = uVar7 - 1;
        pcVar10 = pcVar9 + 1;
        cVar1 = *pcVar9;
        pcVar9 = pcVar10;
      } while (cVar1 != '\0');
      uVar7 = ~uVar7;
      pcVar9 = pcVar10 + -uVar7;
      pcVar10 = (char *)&DAT_00557cd4;
      for (uVar8 = uVar7 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
        *(undefined4 *)pcVar10 = *(undefined4 *)pcVar9;
        pcVar9 = pcVar9 + 4;
        pcVar10 = pcVar10 + 4;
      }
      for (uVar7 = uVar7 & 3; uVar7 != 0; uVar7 = uVar7 - 1) {
        *pcVar10 = *pcVar9;
        pcVar9 = pcVar9 + 1;
        pcVar10 = pcVar10 + 1;
      }
      thunk_FUN_0044a7f0(&DAT_00557cd4,0,0);
      DAT_00632cb4 = 0;
      thunk_FUN_004a4dc0();
      DAT_00557d38 = 0;
      thunk_FUN_00453db0(0xff000000);
      thunk_FUN_00453f40(0);
      DAT_00558194 = 0;
      thunk_FUN_0041b9a0(0);
      thunk_FUN_0046d8b0();
      DAT_00632cb4 = 0;
      if (DAT_0055a0c8 != 0) {
        thunk_FUN_00457ad0(0x7d,0);
      }
    }
    if (DAT_00557d38 == 2) {
      _DAT_005581e4 = 1;
      DAT_00557c88 = thunk_FUN_0045a380();
      DAT_00557cd0 = thunk_FUN_0045a3a0();
      DAT_00557d2c = DAT_006473cc;
      DAT_006473cc = 0;
      FUN_004b364e(auStack_400,s__s__s_004d30fc,s_demos_win_004d316c,(&DAT_00557c90)[DAT_00558198]);
      thunk_FUN_0044a7f0(0,auStack_400,0);
      DAT_00632cb4 = 0;
      thunk_FUN_004a4dc0();
      DAT_00557d38 = 0;
      DAT_00558198 = (DAT_00558198 + 1) % DAT_005581bc;
      thunk_FUN_00453db0(0xff000000);
      thunk_FUN_00453f40(0);
      DAT_00558194 = 1;
      DAT_0056600c = 3;
      if (DAT_0055a0c8 != 0) {
        thunk_FUN_00457ad0(0x7d,0);
      }
    }
    if (DAT_00557d38 != 6) {
      if (DAT_00557d38 == 5) {
        DAT_00557d38 = 0;
        thunk_FUN_00443340();
      }
      if (DAT_00557d38 == 0xf) {
        DAT_00557d38 = 0;
        iVar2 = thunk_FUN_0045d1e0();
        _DAT_00557cf8 = _DAT_00557cf8 + iVar2;
        iVar2 = thunk_FUN_0045c630();
        if (iVar2 != 0) {
          thunk_FUN_0045d1c0();
          DAT_005581ac = 0;
          iVar2 = _strncmp(&DAT_0055a888,s_movies_outro_004d3178,0xc);
          if (iVar2 != 0) {
            return 1;
          }
          thunk_FUN_004b1a70(0);
          DAT_00557d38 = 0xe;
          goto LAB_0044b1e9;
        }
        thunk_FUN_00443340();
        iVar2 = thunk_FUN_004a4c90();
        thunk_FUN_004a4cf0(iVar2 - _DAT_00557cf8);
      }
      if (DAT_00557d38 == 9) {
        thunk_FUN_0044a5d0();
      }
      if (DAT_00557d38 == 8) {
        DAT_00557d38 = 0;
        if ((DAT_005581a4 != 0) || (DAT_005581a8 != 0)) goto LAB_0044b1e9;
        iVar2 = -1;
        pcVar9 = &DAT_005581f4;
        do {
          if (iVar2 == 0) break;
          iVar2 = iVar2 + -1;
          cVar1 = *pcVar9;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 != '\0');
        if (iVar2 == -2) goto LAB_0044b1e9;
        FUN_004b364e(auStack_400,s__s__i_dw2_004d30ec,&DAT_005581f4,DAT_005582f4);
        thunk_FUN_00443340();
        thunk_FUN_00434c60(0,auStack_400);
        DAT_005581a8 = 1;
      }
      if (DAT_00557d38 == 10) {
        DAT_00557d38 = 0;
        if (DAT_005581a4 != 0) {
          thunk_FUN_004344a0();
          thunk_FUN_00460600();
          DAT_005581a4 = 0;
        }
        if (DAT_005581a8 != 0) {
          thunk_FUN_00437fe0();
          thunk_FUN_00460600();
          DAT_005581a8 = 0;
        }
      }
      goto LAB_0044b1e9;
    }
  }
  DAT_005581dc = 3;
  if (DAT_0055ace8 == 0) {
    thunk_FUN_0044a7f0(&DAT_004d3164,0,&DAT_004d3164);
    thunk_FUN_00453db0(0xff000000);
    thunk_FUN_00453f70(0xfa);
  }
  else {
    DAT_004da468 = 100;
    thunk_FUN_0045d210(100);
    thunk_FUN_0045a1c0(&PTR_s__Continue__004d5ff8,thunk_FUN_00449b50,1,0xffffffff,1);
    thunk_FUN_0045d2a0();
  }
  DAT_00632cb4 = 0;
  thunk_FUN_004a4dc0();
  DAT_00557d38 = 0;
  DAT_00558194 = 0;
  DAT_00557d40 = 1;
LAB_0044b1e9:
  if (bVar12) {
    thunk_FUN_0044e140();
  }
  if (DAT_00632cb4 == 0) {
    if ((DAT_0063552c == 0) || (DAT_005581a8 == 0)) {
      thunk_FUN_00494d70();
      if (DAT_00557d3c == 0) {
        if (DAT_005581a8 == 0) {
          thunk_FUN_004485b0();
        }
        else {
          thunk_FUN_00448b80();
        }
      }
      thunk_FUN_00448d60();
      DAT_00557d3c = DAT_00557d3c + 1;
      _DAT_00557d00 = 125.0 / (double)DAT_004d2d50 + _DAT_00557d30;
      fVar13 = (float10)FUN_004b314a();
      _DAT_00557d30 = (double)fVar13;
      iVar2 = 0;
      iVar11 = 0;
LAB_0044b2b1:
      do {
        do {
          do {
            iVar5 = thunk_FUN_004a4cb0();
            iVar5 = iVar5 - DAT_00557d3c;
          } while (iVar5 < 1);
          iVar2 = iVar2 + iVar5;
LAB_0044b2cb:
          iVar5 = iVar5 + -1;
          if ((((DAT_00557d38 != 0) && (DAT_00557d38 != 3)) && (DAT_00557d38 != 4)) &&
             (DAT_00557d38 != 0xf)) {
            iVar6 = DAT_005581ac;
            if ((DAT_00557d38 != 0xe) && (iVar6 = DAT_005581ac, DAT_00557d38 != 1)) {
              if (DAT_00557d38 == 0x10) {
                if (0 < DAT_005581ac) goto LAB_0044b345;
                goto LAB_0044b415;
              }
              iVar6 = DAT_005581b0;
              if ((DAT_00557d38 != 0xc) && (DAT_00557d38 != 0xd)) goto LAB_0044b415;
            }
            if (iVar6 < 1) goto LAB_0044b415;
          }
LAB_0044b345:
          if ((DAT_00557d3c & 3) != 0) {
LAB_0044b3c1:
            if (DAT_005581a8 == 0) {
              thunk_FUN_004485b0();
            }
            else {
              thunk_FUN_00448b80();
            }
            iVar11 = iVar11 + 1;
            if (iVar5 != 0) {
              DAT_00557d3c = DAT_00557d3c + 1;
            }
            if ((((DAT_00557d3c & 3) == 0) && (thunk_FUN_00406540(), DAT_00632cb4 != 0)) ||
               (iVar5 < 1)) goto LAB_0044b415;
            goto LAB_0044b2cb;
          }
          if (DAT_00557d38 == 3) {
            DAT_00557d38 = 0;
            thunk_FUN_0041bc60(1);
            thunk_FUN_00453f40(0);
            if (DAT_0055a0c8 != 0) {
              thunk_FUN_00457ad0(0x7d,0);
            }
            iVar5 = 0;
          }
          else if (DAT_00557d38 == 4) {
            DAT_00557d38 = 0;
            thunk_FUN_0041b9a0(1);
          }
          iVar6 = thunk_FUN_0045c520();
          if (iVar6 == 0) goto LAB_0044b3c1;
          iVar6 = thunk_FUN_00429e40();
          if (iVar6 != 0) {
            if ((iVar6 == 0x7c) && (iVar6 = thunk_FUN_0045d190(), iVar6 != 0)) {
              thunk_FUN_00457b10(0x7c,0);
            }
            goto LAB_0044b3c1;
          }
          DAT_00557d38 = 0xf;
LAB_0044b415:
          if (_DAT_00557d00 <= (double)iVar2) goto LAB_0044b4a2;
        } while (((DAT_00557d38 == 0) || (DAT_00557d38 == 3)) ||
                ((DAT_00557d38 == 4 || (DAT_00557d38 == 0xf))));
        iVar5 = DAT_005581ac;
        if (((DAT_00557d38 == 0xe) || (DAT_00557d38 == 1)) || (DAT_00557d38 == 0x10)) {
joined_r0x0044b454:
          if (iVar5 < 1) break;
          goto LAB_0044b2b1;
        }
        if (DAT_00557d38 != 0xc) {
          iVar5 = DAT_005581b0;
          if (DAT_00557d38 == 0xd) goto joined_r0x0044b454;
          break;
        }
      } while (0 < DAT_005581b0);
LAB_0044b4a2:
      thunk_FUN_00477270(iVar11);
      thunk_FUN_00449690(1,DAT_004e4824);
      DAT_004e4824 = 0;
      thunk_FUN_00494d90();
      if (DAT_00557d3c < 0x7e) {
        DAT_00557c8c = 0x7d;
        DAT_00557c84 = 0;
        return 0;
      }
      if (iVar11 < DAT_00557c8c) {
        DAT_00557c8c = iVar11;
      }
      if (DAT_00557c84 < iVar11) {
        DAT_00557c84 = iVar11;
        return 0;
      }
    }
    else {
      thunk_FUN_00448b80();
      if ((DAT_00557d3c + 1) % DAT_004dfb60 == 0) {
        thunk_FUN_00448d60();
        thunk_FUN_00449690(1,1);
        return 0;
      }
    }
  }
  else {
    if (DAT_00557d3c == 0) {
      if (DAT_005581a8 == 0) {
        thunk_FUN_004485b0();
      }
      else {
        thunk_FUN_00448b80();
      }
    }
    thunk_FUN_00429330();
    thunk_FUN_00448d60();
    if (DAT_00557d3c == 0) {
      DAT_00557d3c = 1;
    }
    thunk_FUN_00406540();
    thunk_FUN_00449690(1,DAT_004e4824);
    DAT_004e4824 = 0;
  }
  return 0;
}

