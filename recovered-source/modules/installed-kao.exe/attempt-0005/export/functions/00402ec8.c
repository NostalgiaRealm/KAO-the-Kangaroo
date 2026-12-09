/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402ec8 thunk_FUN_00459e40
 * Signature and identifiers may be inferred. Body: 00402ec8-00402ecc
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00459e40(void)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  float10 fVar7;
  float fStack_8;
  
  if ((DAT_004d8ef8 < 0) || (_DAT_004d8a10 = 0, 7 < DAT_004d8ef8)) {
    _DAT_004d8a10 = 1;
  }
  iVar4 = DAT_0055ac3c;
  if ((DAT_0055ac40 != 0) &&
     (((iVar5 = DAT_0055ac40 + DAT_0055ac3c * 0x34,
       *(int *)(DAT_0055ac40 + 0x18 + DAT_0055ac3c * 0x34) == 0 ||
       ((*(int **)(iVar5 + 0x24) != (int *)0x0 && (**(int **)(iVar5 + 0x24) != 0)))) &&
      (*(int *)(iVar5 + 0xc) != 10)))) {
    piVar3 = (int *)(iVar5 + 0x24);
    iVar5 = DAT_0055ac3c;
    do {
      if ((piVar3[-3] != 0) &&
         ((((int *)*piVar3 == (int *)0x0 || (*(int *)*piVar3 == 0)) &&
          (iVar4 = iVar5, piVar3[-6] != 2)))) break;
      piVar1 = piVar3 + 7;
      piVar3 = piVar3 + 0xd;
      iVar5 = iVar5 + 1;
      iVar4 = DAT_0055ac3c;
    } while (*piVar1 != 10);
  }
  DAT_0055ac3c = iVar4;
  (*DAT_005ccda8)(0x10,1);
  (*DAT_005ccda8)(1,0);
  (*DAT_005ccda8)(2,8);
  if (DAT_0055ac4c == 0) {
    if (DAT_0055ac6c == 0) {
      thunk_FUN_00458a90(DAT_005581e8);
    }
    else {
      DAT_0055ac30 = DAT_0055ac30 + -1;
      (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
                (*(undefined4 *)(DAT_0055ac6c + 0x10),*(undefined4 *)(DAT_0055ac6c + 0x14),
                 DAT_0055ac34,DAT_0055ac30);
      if (DAT_0055ac30 == 0) {
        DAT_0055ac6c = 0;
        fStack_8 = 1.0;
        goto LAB_0045a02a;
      }
    }
    fStack_8 = 1.0;
  }
  else {
    iVar4 = thunk_FUN_004a4c90();
    uVar6 = iVar4 - DAT_0055ac50;
    if (uVar6 < 0x20) {
      uVar6 = 0x1f - uVar6;
    }
    else {
      if (DAT_0055ac40 != DAT_0055ac44) {
        DAT_0055ac40 = DAT_0055ac44;
        iVar2 = *(int *)(DAT_0055ac44 + 0x30);
        iVar5 = DAT_0055ac44 + iVar2 * 0x34;
        DAT_0055ac3c = iVar2;
        if (*(int *)(iVar5 + 0xc) != 10) {
          piVar3 = (int *)(iVar5 + 0x24);
          iVar5 = iVar2;
          do {
            if (((piVar3[-3] != 0) && (((int *)*piVar3 == (int *)0x0 || (*(int *)*piVar3 == 0)))) &&
               (DAT_0055ac3c = iVar5, piVar3[-6] != 2)) break;
            piVar1 = piVar3 + 7;
            piVar3 = piVar3 + 0xd;
            iVar5 = iVar5 + 1;
            DAT_0055ac3c = iVar2;
          } while (*piVar1 != 10);
        }
      }
      if (0x3e < uVar6) {
        DAT_0055ac4c = 0;
        fStack_8 = 1.0;
        DAT_0055ac44 = 0;
        DAT_0055ac54 = iVar4;
        goto LAB_0045a02a;
      }
      uVar6 = uVar6 - 0x1f;
    }
    fVar7 = (float10)fsin((float10)uVar6 * (float10)0.032258064 * (float10)1.5707964);
    fStack_8 = (float)fVar7;
  }
LAB_0045a02a:
  (*DAT_005ccda8)(5,2);
  if (DAT_004d5d94 != 0) {
    thunk_FUN_00493ab0(0x432f0000,0xc2700000,0x43910000,0x43910000,0xffffffff,DAT_0055ab38,0,0,
                       0x3f800000,0x3f800000);
  }
  if (DAT_005581dc == 2) {
    if (DAT_005581e0 < 0x14e) goto LAB_0045a0b0;
  }
  else if ((DAT_005581dc != 0) && (DAT_005581dc != 3)) goto LAB_0045a0b0;
  thunk_FUN_004594f0(fStack_8,0xff);
LAB_0045a0b0:
  (*DAT_005ccda8)(0x10,0);
  (*DAT_005ccda8)(2,8);
  return;
}

