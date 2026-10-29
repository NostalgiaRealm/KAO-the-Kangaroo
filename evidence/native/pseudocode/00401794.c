// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401794

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00458a90(int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  float fVar3;
  uint *puVar4;
  float *pfVar5;
  float fVar6;
  bool bVar7;
  uint uVar8;
  uint uVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  
  DAT_0055ac70 = 0;
  uVar9 = thunk_FUN_004a4c90();
  uVar8 = DAT_0055ac48;
  if ((param_1 == 0) && (DAT_0055ac48 <= uVar9)) {
    uVar8 = uVar9;
    if (DAT_0055ac58 == 0) {
      puVar2 = (undefined4 *)(DAT_0055ac40 + DAT_0055ac3c * 0x34);
      iVar12 = DAT_0055ac3c;
      if (*(int *)(DAT_0055ac40 + 0xc + DAT_0055ac3c * 0x34) == 2) {
        iVar12 = puVar2[5];
        if ((iVar12 < 0) || (0xd < iVar12)) {
          thunk_FUN_0042ec60(s_Bad_keydef__i_for_menu_item___s__004d5f68,iVar12,*puVar2);
        }
        iVar12 = DAT_0055ac3c;
        if ((DAT_0055a787 != '\0') || (DAT_0055a6c2 != '\0')) {
          (&DAT_00628be0)[puVar2[5]] = 0;
          _DAT_0055ac5c = uVar9;
        }
        if ((DAT_0055a6d0 != '\0') && (DAT_0055a6b0 == 0x1c)) {
          DAT_0055a6b0 = 0;
          DAT_0055ac58 = 1;
          _DAT_0055ac5c = uVar9;
        }
      }
      iVar14 = DAT_0055ac40 + iVar12 * 0x34;
      iVar15 = *(int *)(DAT_0055ac40 + 0xc + iVar12 * 0x34);
      if ((((iVar15 == 8) || (iVar15 == 7)) && (DAT_0055a6d0 != '\0')) && (DAT_0055a6b0 == 0x1c)) {
        DAT_0055a6b0 = 0;
        puVar4 = *(uint **)(iVar14 + 0x28);
        if (puVar4 != (uint *)0x0) {
          *puVar4 = (uint)(*puVar4 == 0);
          (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                    (*(undefined4 *)(iVar14 + 0x10),*(undefined4 *)(iVar14 + 0x14),0,
                     *(undefined4 *)(iVar14 + 0x2c));
          iVar12 = DAT_0055ac3c;
          if ((0 < *(int *)(iVar14 + 0x2c)) &&
             ((*(int *)(iVar14 + 0x10) == 0xc || (*(int *)(iVar14 + 0x10) == 0x1d)))) {
            DAT_0055ac30 = *(undefined4 *)(iVar14 + 0x2c);
            DAT_0055ac34 = 0;
            DAT_0055ac6c = iVar14;
          }
        }
      }
      iVar14 = DAT_0055ac40 + iVar12 * 0x34;
      if ((*(int *)(iVar14 + 0xc) == 5) || (*(int *)(iVar14 + 0xc) == 4)) {
        pfVar5 = *(float **)(iVar14 + 0x28);
        fVar3 = *pfVar5;
        if (DAT_0055a77f != '\0') {
          fVar3 = fVar3 - _DAT_004c765c;
        }
        if (DAT_0055a781 != '\0') {
          fVar3 = fVar3 + _DAT_004c765c;
        }
        fVar6 = _DAT_004c7084;
        if ((_DAT_004c7084 <= fVar3) && (fVar6 = fVar3, _DAT_004c707c <= fVar3)) {
          fVar6 = _DAT_004c707c;
        }
        if (fVar6 != *pfVar5) {
          *pfVar5 = fVar6;
          (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                    (*(undefined4 *)(iVar14 + 0x10),*(undefined4 *)(iVar14 + 0x14),2,
                     *(undefined4 *)(iVar14 + 0x2c));
          iVar12 = DAT_0055ac3c;
        }
      }
      if (((DAT_0055a77c != '\0') && (DAT_0055a6b0 == 200)) &&
         (DAT_0055a6b0 = 0, _DAT_0055ac5c = uVar9, iVar12 != 0)) {
        iVar14 = iVar12 + -1;
        if (-1 < iVar14) {
          piVar10 = (int *)(DAT_0055ac40 + iVar12 * 0x34 + -0x10);
          do {
            if ((piVar10[-3] != 0) && (((int *)*piVar10 == (int *)0x0 || (*(int *)*piVar10 == 0))))
            {
              thunk_FUN_0049e620(DAT_004d5d9c,0,0,0,0,0);
              iVar12 = DAT_0055ac3c;
              if (iVar14 != DAT_0055ac3c) {
                iVar12 = DAT_0055ac40 + DAT_0055ac3c * 0x34;
                (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                          (*(undefined4 *)(iVar12 + 0x10),*(undefined4 *)(iVar12 + 0x14),4,
                           *(undefined4 *)(DAT_0055ac40 + 0x2c + DAT_0055ac3c * 0x34));
                iVar15 = DAT_0055ac40 + iVar14 * 0x34;
                DAT_0055ac3c = iVar14;
                (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                          (*(undefined4 *)(iVar15 + 0x10),
                           *(undefined4 *)(DAT_0055ac40 + 0x14 + iVar14 * 0x34),1,
                           *(undefined4 *)(DAT_0055ac40 + 0x2c + iVar14 * 0x34));
                if ((*(int *)(iVar15 + 0x10) == 10) || (*(int *)(iVar15 + 0x10) == 0xb)) {
                  bVar7 = true;
                }
                else {
                  bVar7 = false;
                }
                iVar12 = DAT_0055ac3c;
                if ((0 < *(int *)(iVar15 + 0x2c)) && (bVar7)) {
                  DAT_0055ac30 = *(undefined4 *)(iVar15 + 0x2c);
                  DAT_0055ac34 = 1;
                  DAT_0055ac6c = iVar15;
                }
              }
              break;
            }
            piVar10 = piVar10 + -0xd;
            iVar14 = iVar14 + -1;
          } while (-1 < iVar14);
        }
      }
      if ((DAT_0055a784 != '\0') && (DAT_0055a6b0 == 0xd0)) {
        iVar14 = iVar12 + 1;
        DAT_0055a6b0 = 0;
        iVar15 = DAT_0055ac40 + iVar14 * 0x34;
        _DAT_0055ac5c = uVar9;
        if (*(int *)(iVar15 + 0xc) != 10) {
          piVar10 = (int *)(iVar15 + 0x24);
          do {
            if ((piVar10[-3] != 0) && (((int *)*piVar10 == (int *)0x0 || (*(int *)*piVar10 == 0))))
            {
              thunk_FUN_0049e620(DAT_004d5d9c,0,0,0,0,0);
              iVar12 = DAT_0055ac3c;
              if (iVar14 != DAT_0055ac3c) {
                iVar12 = DAT_0055ac40 + DAT_0055ac3c * 0x34;
                (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                          (*(undefined4 *)(iVar12 + 0x10),*(undefined4 *)(iVar12 + 0x14),4,
                           *(undefined4 *)(DAT_0055ac40 + 0x2c + DAT_0055ac3c * 0x34));
                iVar15 = DAT_0055ac40 + iVar14 * 0x34;
                DAT_0055ac3c = iVar14;
                (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                          (*(undefined4 *)(iVar15 + 0x10),
                           *(undefined4 *)(DAT_0055ac40 + 0x14 + iVar14 * 0x34),1,
                           *(undefined4 *)(DAT_0055ac40 + 0x2c + iVar14 * 0x34));
                if ((*(int *)(iVar15 + 0x10) == 10) || (*(int *)(iVar15 + 0x10) == 0xb)) {
                  bVar7 = true;
                }
                else {
                  bVar7 = false;
                }
                iVar12 = DAT_0055ac3c;
                if ((0 < *(int *)(iVar15 + 0x2c)) && (bVar7)) {
                  DAT_0055ac30 = *(undefined4 *)(iVar15 + 0x2c);
                  DAT_0055ac34 = 1;
                  DAT_0055ac6c = iVar15;
                }
              }
              break;
            }
            piVar1 = piVar10 + 7;
            piVar10 = piVar10 + 0xd;
            iVar14 = iVar14 + 1;
          } while (*piVar1 != 10);
        }
      }
      iVar14 = 0;
      if ((DAT_0055a6b4._1_1_ != '\0') && (DAT_0055a6b0 == 1)) {
        iVar11 = 0;
        piVar10 = (int *)(DAT_0055ac40 + 0xc);
        iVar15 = *(int *)(DAT_0055ac40 + 0xc);
        while (iVar15 != 10) {
          piVar10 = piVar10 + 0xd;
          iVar11 = iVar11 + 1;
          iVar15 = *piVar10;
        }
        iVar15 = DAT_0055ac40 + iVar11 * 0x34;
        _DAT_0055ac5c = uVar9;
        if (*(int *)(DAT_0055ac40 + 0x1c + iVar11 * 0x34) != 0) {
          *(int *)(DAT_0055ac40 + 0x30) = iVar12;
          iVar14 = *(int *)(iVar15 + 0x1c);
          DAT_0055a6b0 = 0;
          iVar12 = DAT_0055ac40 + DAT_0055ac3c * 0x34;
          (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                    (*(undefined4 *)(iVar12 + 0x10),*(undefined4 *)(iVar12 + 0x14),4,
                     *(undefined4 *)(DAT_0055ac40 + 0x2c + DAT_0055ac3c * 0x34));
          iVar12 = *(int *)(iVar14 + 0x30);
          (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                    (*(undefined4 *)(iVar14 + iVar12 * 0x34 + 0x10),
                     *(undefined4 *)(iVar14 + 0x14 + iVar12 * 0x34),3,
                     *(undefined4 *)(iVar14 + 0x2c + iVar12 * 0x34));
          iVar12 = DAT_0055ac3c;
        }
      }
      if ((0 < (int)*(uint *)(DAT_0055ac40 + 0x20)) &&
         (*(uint *)(DAT_0055ac40 + 0x20) < uVar9 - DAT_0055ac54)) {
        iVar13 = 0;
        iVar15 = DAT_0055ac40 + 0xc;
        iVar11 = *(int *)(DAT_0055ac40 + 0xc);
        while (iVar11 != 10) {
          if (iVar11 == 6) {
            if ((-1 < iVar13) &&
               (iVar15 = *(int *)(DAT_0055ac40 + 0x1c + iVar13 * 0x34), iVar15 != 0)) {
              iVar14 = iVar15;
            }
            break;
          }
          piVar10 = (int *)(iVar15 + 0x34);
          iVar15 = iVar15 + 0x34;
          iVar13 = iVar13 + 1;
          iVar11 = *piVar10;
        }
      }
      if ((DAT_0055a6d0 != '\0') && (DAT_0055a6b0 == 0x1c)) {
        DAT_0055a6b0 = 0;
        iVar15 = DAT_0055ac40 + iVar12 * 0x34;
        _DAT_0055ac5c = uVar9;
        (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                  (*(undefined4 *)(iVar15 + 0x10),*(undefined4 *)(iVar15 + 0x14),0,
                   *(undefined4 *)(DAT_0055ac40 + 0x2c + iVar12 * 0x34));
        if ((0 < *(int *)(iVar15 + 0x2c)) &&
           ((*(int *)(iVar15 + 0x10) == 0xc || (*(int *)(iVar15 + 0x10) == 0x1d)))) {
          DAT_0055ac30 = *(undefined4 *)(iVar15 + 0x2c);
          DAT_0055ac34 = 0;
          DAT_0055ac6c = iVar15;
        }
        if (*(int *)(iVar15 + 0x1c) != 0) {
          *(int *)(DAT_0055ac40 + 0x30) = DAT_0055ac3c;
          iVar14 = DAT_0055ac70;
          if (DAT_0055ac70 == 0) {
            iVar14 = *(int *)(iVar15 + 0x1c);
          }
          iVar12 = *(int *)(iVar14 + 0x30);
          iVar15 = iVar12;
          if (*(int *)(iVar14 + 0xc + iVar12 * 0x34) != 10) {
            piVar10 = (int *)(iVar14 + iVar12 * 0x34 + 0x24);
            iVar11 = iVar12;
            do {
              if ((piVar10[-3] != 0) &&
                 ((((int *)*piVar10 == (int *)0x0 || (*(int *)*piVar10 == 0)) &&
                  (iVar15 = iVar11, piVar10[-6] != 2)))) break;
              piVar1 = piVar10 + 7;
              piVar10 = piVar10 + 0xd;
              iVar11 = iVar11 + 1;
              iVar15 = iVar12;
            } while (*piVar1 != 10);
          }
          iVar12 = iVar14 + iVar15 * 0x34;
          (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                    (*(undefined4 *)(iVar12 + 0x10),*(undefined4 *)(iVar14 + 0x14 + iVar15 * 0x34),1
                     ,*(undefined4 *)(iVar14 + 0x2c + iVar15 * 0x34));
          if ((*(int *)(iVar12 + 0x10) == 10) || (*(int *)(iVar12 + 0x10) == 0xb)) {
            bVar7 = true;
          }
          else {
            bVar7 = false;
          }
          if ((0 < *(int *)(iVar12 + 0x2c)) && (bVar7)) {
            DAT_0055ac30 = *(undefined4 *)(iVar12 + 0x2c);
            DAT_0055ac34 = 1;
            DAT_0055ac6c = iVar12;
          }
        }
      }
      if (iVar14 != 0) {
        DAT_0055ac4c = 1;
        DAT_0055ac44 = iVar14;
        DAT_0055ac50 = uVar9;
        thunk_FUN_0049e620(DAT_004d5d98,0,0,0,0,0);
      }
    }
    else if (DAT_0055a6b0 != 0) {
      DAT_0055ac58 = 0;
      puVar2 = (undefined4 *)(DAT_0055ac40 + DAT_0055ac3c * 0x34);
      iVar12 = *(int *)(DAT_0055ac40 + 0x14 + DAT_0055ac3c * 0x34);
      if ((iVar12 < 0) || (0xd < iVar12)) {
        thunk_FUN_0042ec60(s_Bad_keydef__i_for_menu_item___s__004d5f68,iVar12,*puVar2);
      }
      iVar12 = puVar2[5];
      piVar10 = &DAT_00628be0;
      do {
        if (*piVar10 == DAT_0055a6b0) {
          *piVar10 = 0;
        }
        piVar10 = piVar10 + 1;
      } while ((int)piVar10 < 0x628c18);
      (&DAT_00628be0)[iVar12] = DAT_0055a6b0;
      DAT_0055a6b0 = 0;
      _DAT_0055ac5c = uVar9;
    }
  }
  DAT_0055ac48 = uVar8;
  if ((((DAT_005581e8 != 0) && (DAT_0055ac60 != 0)) && (0xea6 < uVar9 - _DAT_0055ac5c)) &&
     ((DAT_006473cc == 0 && (DAT_00632cb4 == 0)))) {
    DAT_00557d38 = 2;
  }
  return;
}


