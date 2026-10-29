/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401794 thunk_FUN_00458a90
 * Signature and identifiers may be inferred. Body: 00401794-00401798
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00458a90(int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  float fVar3;
  uint *puVar4;
  float *pfVar5;
  bool bVar6;
  uint uVar7;
  uint uVar8;
  int *piVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  
  DAT_0055ac70 = 0;
  uVar8 = thunk_FUN_004a4c90();
  uVar7 = DAT_0055ac48;
  if ((param_1 == 0) && (DAT_0055ac48 <= uVar8)) {
    uVar7 = uVar8;
    if (DAT_0055ac58 == 0) {
      puVar2 = (undefined4 *)(DAT_0055ac40 + DAT_0055ac3c * 0x34);
      iVar11 = DAT_0055ac3c;
      if (*(int *)(DAT_0055ac40 + 0xc + DAT_0055ac3c * 0x34) == 2) {
        iVar11 = puVar2[5];
        if ((iVar11 < 0) || (0xd < iVar11)) {
          thunk_FUN_0042ec60(s_Bad_keydef__i_for_menu_item___s__004d5f68,iVar11,*puVar2);
        }
        iVar11 = DAT_0055ac3c;
        if ((DAT_0055a787 != '\0') || (DAT_0055a6c2 != '\0')) {
          (&DAT_00628be0)[puVar2[5]] = 0;
          _DAT_0055ac5c = uVar8;
        }
        if ((DAT_0055a6d0 != '\0') && (DAT_0055a6b0 == 0x1c)) {
          DAT_0055a6b0 = 0;
          DAT_0055ac58 = 1;
          _DAT_0055ac5c = uVar8;
        }
      }
      iVar13 = DAT_0055ac40 + iVar11 * 0x34;
      iVar14 = *(int *)(DAT_0055ac40 + 0xc + iVar11 * 0x34);
      if ((((iVar14 == 8) || (iVar14 == 7)) && (DAT_0055a6d0 != '\0')) && (DAT_0055a6b0 == 0x1c)) {
        DAT_0055a6b0 = 0;
        puVar4 = *(uint **)(iVar13 + 0x28);
        if (puVar4 != (uint *)0x0) {
          *puVar4 = (uint)(*puVar4 == 0);
          (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                    (*(undefined4 *)(iVar13 + 0x10),*(undefined4 *)(iVar13 + 0x14),0,
                     *(undefined4 *)(iVar13 + 0x2c));
          iVar11 = DAT_0055ac3c;
          if ((0 < *(int *)(iVar13 + 0x2c)) &&
             ((*(int *)(iVar13 + 0x10) == 0xc || (*(int *)(iVar13 + 0x10) == 0x1d)))) {
            DAT_0055ac30 = *(undefined4 *)(iVar13 + 0x2c);
            DAT_0055ac34 = 0;
            DAT_0055ac6c = iVar13;
          }
        }
      }
      iVar13 = DAT_0055ac40 + iVar11 * 0x34;
      if ((*(int *)(iVar13 + 0xc) == 5) || (*(int *)(iVar13 + 0xc) == 4)) {
        pfVar5 = *(float **)(iVar13 + 0x28);
        fVar3 = *pfVar5;
        if (DAT_0055a77f != '\0') {
          fVar3 = fVar3 - 0.01;
        }
        if (DAT_0055a781 != '\0') {
          fVar3 = fVar3 + 0.01;
        }
        if (0.0 <= fVar3) {
          if (1.0 <= fVar3) {
            fVar3 = 1.0;
          }
        }
        else {
          fVar3 = 0.0;
        }
        if (fVar3 != *pfVar5) {
          *pfVar5 = fVar3;
          (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                    (*(undefined4 *)(iVar13 + 0x10),*(undefined4 *)(iVar13 + 0x14),2,
                     *(undefined4 *)(iVar13 + 0x2c));
          iVar11 = DAT_0055ac3c;
        }
      }
      if (((DAT_0055a77c != '\0') && (DAT_0055a6b0 == 200)) &&
         (DAT_0055a6b0 = 0, _DAT_0055ac5c = uVar8, iVar11 != 0)) {
        iVar13 = iVar11 + -1;
        if (-1 < iVar13) {
          piVar9 = (int *)(DAT_0055ac40 + iVar11 * 0x34 + -0x10);
          do {
            if ((piVar9[-3] != 0) && (((int *)*piVar9 == (int *)0x0 || (*(int *)*piVar9 == 0)))) {
              thunk_FUN_0049e620(DAT_004d5d9c,0,0,0,0,0);
              iVar11 = DAT_0055ac3c;
              if (iVar13 != DAT_0055ac3c) {
                iVar11 = DAT_0055ac40 + DAT_0055ac3c * 0x34;
                (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                          (*(undefined4 *)(iVar11 + 0x10),*(undefined4 *)(iVar11 + 0x14),4,
                           *(undefined4 *)(DAT_0055ac40 + 0x2c + DAT_0055ac3c * 0x34));
                iVar14 = DAT_0055ac40 + iVar13 * 0x34;
                DAT_0055ac3c = iVar13;
                (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                          (*(undefined4 *)(iVar14 + 0x10),
                           *(undefined4 *)(DAT_0055ac40 + 0x14 + iVar13 * 0x34),1,
                           *(undefined4 *)(DAT_0055ac40 + 0x2c + iVar13 * 0x34));
                if ((*(int *)(iVar14 + 0x10) == 10) || (*(int *)(iVar14 + 0x10) == 0xb)) {
                  bVar6 = true;
                }
                else {
                  bVar6 = false;
                }
                iVar11 = DAT_0055ac3c;
                if ((0 < *(int *)(iVar14 + 0x2c)) && (bVar6)) {
                  DAT_0055ac30 = *(undefined4 *)(iVar14 + 0x2c);
                  DAT_0055ac34 = 1;
                  DAT_0055ac6c = iVar14;
                }
              }
              break;
            }
            piVar9 = piVar9 + -0xd;
            iVar13 = iVar13 + -1;
          } while (-1 < iVar13);
        }
      }
      if ((DAT_0055a784 != '\0') && (DAT_0055a6b0 == 0xd0)) {
        iVar13 = iVar11 + 1;
        DAT_0055a6b0 = 0;
        iVar14 = DAT_0055ac40 + iVar13 * 0x34;
        _DAT_0055ac5c = uVar8;
        if (*(int *)(iVar14 + 0xc) != 10) {
          piVar9 = (int *)(iVar14 + 0x24);
          do {
            if ((piVar9[-3] != 0) && (((int *)*piVar9 == (int *)0x0 || (*(int *)*piVar9 == 0)))) {
              thunk_FUN_0049e620(DAT_004d5d9c,0,0,0,0,0);
              iVar11 = DAT_0055ac3c;
              if (iVar13 != DAT_0055ac3c) {
                iVar11 = DAT_0055ac40 + DAT_0055ac3c * 0x34;
                (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                          (*(undefined4 *)(iVar11 + 0x10),*(undefined4 *)(iVar11 + 0x14),4,
                           *(undefined4 *)(DAT_0055ac40 + 0x2c + DAT_0055ac3c * 0x34));
                iVar14 = DAT_0055ac40 + iVar13 * 0x34;
                DAT_0055ac3c = iVar13;
                (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                          (*(undefined4 *)(iVar14 + 0x10),
                           *(undefined4 *)(DAT_0055ac40 + 0x14 + iVar13 * 0x34),1,
                           *(undefined4 *)(DAT_0055ac40 + 0x2c + iVar13 * 0x34));
                if ((*(int *)(iVar14 + 0x10) == 10) || (*(int *)(iVar14 + 0x10) == 0xb)) {
                  bVar6 = true;
                }
                else {
                  bVar6 = false;
                }
                iVar11 = DAT_0055ac3c;
                if ((0 < *(int *)(iVar14 + 0x2c)) && (bVar6)) {
                  DAT_0055ac30 = *(undefined4 *)(iVar14 + 0x2c);
                  DAT_0055ac34 = 1;
                  DAT_0055ac6c = iVar14;
                }
              }
              break;
            }
            piVar1 = piVar9 + 7;
            piVar9 = piVar9 + 0xd;
            iVar13 = iVar13 + 1;
          } while (*piVar1 != 10);
        }
      }
      iVar13 = 0;
      if ((DAT_0055a6b4._1_1_ != '\0') && (DAT_0055a6b0 == 1)) {
        iVar10 = 0;
        piVar9 = (int *)(DAT_0055ac40 + 0xc);
        iVar14 = *(int *)(DAT_0055ac40 + 0xc);
        while (iVar14 != 10) {
          piVar9 = piVar9 + 0xd;
          iVar10 = iVar10 + 1;
          iVar14 = *piVar9;
        }
        iVar14 = DAT_0055ac40 + iVar10 * 0x34;
        _DAT_0055ac5c = uVar8;
        if (*(int *)(DAT_0055ac40 + 0x1c + iVar10 * 0x34) != 0) {
          *(int *)(DAT_0055ac40 + 0x30) = iVar11;
          iVar13 = *(int *)(iVar14 + 0x1c);
          DAT_0055a6b0 = 0;
          iVar11 = DAT_0055ac40 + DAT_0055ac3c * 0x34;
          (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                    (*(undefined4 *)(iVar11 + 0x10),*(undefined4 *)(iVar11 + 0x14),4,
                     *(undefined4 *)(DAT_0055ac40 + 0x2c + DAT_0055ac3c * 0x34));
          iVar11 = *(int *)(iVar13 + 0x30);
          (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                    (*(undefined4 *)(iVar13 + iVar11 * 0x34 + 0x10),
                     *(undefined4 *)(iVar13 + 0x14 + iVar11 * 0x34),3,
                     *(undefined4 *)(iVar13 + 0x2c + iVar11 * 0x34));
          iVar11 = DAT_0055ac3c;
        }
      }
      if ((0 < (int)*(uint *)(DAT_0055ac40 + 0x20)) &&
         (*(uint *)(DAT_0055ac40 + 0x20) < uVar8 - DAT_0055ac54)) {
        iVar12 = 0;
        iVar14 = DAT_0055ac40 + 0xc;
        iVar10 = *(int *)(DAT_0055ac40 + 0xc);
        while (iVar10 != 10) {
          if (iVar10 == 6) {
            if ((-1 < iVar12) &&
               (iVar14 = *(int *)(DAT_0055ac40 + 0x1c + iVar12 * 0x34), iVar14 != 0)) {
              iVar13 = iVar14;
            }
            break;
          }
          piVar9 = (int *)(iVar14 + 0x34);
          iVar14 = iVar14 + 0x34;
          iVar12 = iVar12 + 1;
          iVar10 = *piVar9;
        }
      }
      if ((DAT_0055a6d0 != '\0') && (DAT_0055a6b0 == 0x1c)) {
        DAT_0055a6b0 = 0;
        iVar14 = DAT_0055ac40 + iVar11 * 0x34;
        _DAT_0055ac5c = uVar8;
        (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                  (*(undefined4 *)(iVar14 + 0x10),*(undefined4 *)(iVar14 + 0x14),0,
                   *(undefined4 *)(DAT_0055ac40 + 0x2c + iVar11 * 0x34));
        if ((0 < *(int *)(iVar14 + 0x2c)) &&
           ((*(int *)(iVar14 + 0x10) == 0xc || (*(int *)(iVar14 + 0x10) == 0x1d)))) {
          DAT_0055ac30 = *(undefined4 *)(iVar14 + 0x2c);
          DAT_0055ac34 = 0;
          DAT_0055ac6c = iVar14;
        }
        if (*(int *)(iVar14 + 0x1c) != 0) {
          *(int *)(DAT_0055ac40 + 0x30) = DAT_0055ac3c;
          iVar13 = DAT_0055ac70;
          if (DAT_0055ac70 == 0) {
            iVar13 = *(int *)(iVar14 + 0x1c);
          }
          iVar11 = *(int *)(iVar13 + 0x30);
          iVar14 = iVar11;
          if (*(int *)(iVar13 + 0xc + iVar11 * 0x34) != 10) {
            piVar9 = (int *)(iVar13 + iVar11 * 0x34 + 0x24);
            iVar10 = iVar11;
            do {
              if ((piVar9[-3] != 0) &&
                 ((((int *)*piVar9 == (int *)0x0 || (*(int *)*piVar9 == 0)) &&
                  (iVar14 = iVar10, piVar9[-6] != 2)))) break;
              piVar1 = piVar9 + 7;
              piVar9 = piVar9 + 0xd;
              iVar10 = iVar10 + 1;
              iVar14 = iVar11;
            } while (*piVar1 != 10);
          }
          iVar11 = iVar13 + iVar14 * 0x34;
          (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                    (*(undefined4 *)(iVar11 + 0x10),*(undefined4 *)(iVar13 + 0x14 + iVar14 * 0x34),1
                     ,*(undefined4 *)(iVar13 + 0x2c + iVar14 * 0x34));
          if ((*(int *)(iVar11 + 0x10) == 10) || (*(int *)(iVar11 + 0x10) == 0xb)) {
            bVar6 = true;
          }
          else {
            bVar6 = false;
          }
          if ((0 < *(int *)(iVar11 + 0x2c)) && (bVar6)) {
            DAT_0055ac30 = *(undefined4 *)(iVar11 + 0x2c);
            DAT_0055ac34 = 1;
            DAT_0055ac6c = iVar11;
          }
        }
      }
      if (iVar13 != 0) {
        DAT_0055ac4c = 1;
        DAT_0055ac44 = iVar13;
        DAT_0055ac50 = uVar8;
        thunk_FUN_0049e620(DAT_004d5d98,0,0,0,0,0);
      }
    }
    else if (DAT_0055a6b0 != 0) {
      DAT_0055ac58 = 0;
      puVar2 = (undefined4 *)(DAT_0055ac40 + DAT_0055ac3c * 0x34);
      iVar11 = *(int *)(DAT_0055ac40 + 0x14 + DAT_0055ac3c * 0x34);
      if ((iVar11 < 0) || (0xd < iVar11)) {
        thunk_FUN_0042ec60(s_Bad_keydef__i_for_menu_item___s__004d5f68,iVar11,*puVar2);
      }
      iVar11 = puVar2[5];
      piVar9 = &DAT_00628be0;
      do {
        if (*piVar9 == DAT_0055a6b0) {
          *piVar9 = 0;
        }
        piVar9 = piVar9 + 1;
      } while ((int)piVar9 < 0x628c18);
      (&DAT_00628be0)[iVar11] = DAT_0055a6b0;
      DAT_0055a6b0 = 0;
      _DAT_0055ac5c = uVar8;
    }
  }
  DAT_0055ac48 = uVar7;
  if ((((DAT_005581e8 != 0) && (DAT_0055ac60 != 0)) && (0xea6 < uVar8 - _DAT_0055ac5c)) &&
     ((DAT_006473cc == 0 && (DAT_00632cb4 == 0)))) {
    DAT_00557d38 = 2;
  }
  return;
}

