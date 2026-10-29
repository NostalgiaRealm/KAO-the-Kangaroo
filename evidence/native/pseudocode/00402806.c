// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402806

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004aac30(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uStack_28;
  int iStack_24;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  if (param_1 == 0) {
    uStack_28 = 0;
    if (DAT_00635740 != 0) {
      iVar4 = 0;
      do {
        iVar5 = iVar4 + DAT_00635744;
        if ((DAT_004d2d48 & *(uint *)(iVar4 + 0x34 + DAT_00635744)) != 0) {
          if ((-1 < *(int *)(iVar5 + 0x6c)) && (iVar2 = __ftol(), 500 < iVar2)) {
            *(undefined4 *)(iVar5 + 0x60) = 0;
            *(undefined4 *)(iVar5 + 0x68) = 1;
            *(undefined4 *)(iVar5 + 0x6c) = 0xffffffff;
            *(undefined4 *)(iVar5 + 0x10c) = 1;
          }
          if (*(int *)(iVar5 + 0x10c) == 0) {
            iVar3 = *(int *)(*(int *)(iVar5 + 0xfc) + 0x38 + *(int *)(iVar5 + 0x104) * 0x7c);
            iVar2 = *(int *)(iVar5 + 0xfc) + *(int *)(iVar5 + 0x104) * 0x7c;
            iVar1 = *(int *)(iVar5 + 0x100);
            if (*(int *)(iVar5 + 0x8c) == 0) {
              *(int *)(iVar5 + 0x100) = iVar1 + 1;
              if (iVar1 + 1 == iVar3) {
                if (*(int *)(iVar2 + 0x44) == 0) {
                  *(int *)(iVar5 + 0x100) = iVar3 + -1;
LAB_004aad0c:
                  *(undefined4 *)(iVar5 + 0x10c) = 1;
                  *(undefined4 *)(iVar5 + 0x110) = 1;
                }
                else {
                  *(undefined4 *)(iVar5 + 0x100) = 0;
                }
              }
            }
            else if (iVar1 == 0) {
              if (*(int *)(iVar2 + 0x44) == 0) goto LAB_004aad0c;
              *(int *)(iVar5 + 0x100) = iVar3 + -1;
            }
            else {
              *(int *)(iVar5 + 0x100) = iVar1 + -1;
            }
          }
        }
        uStack_28 = uStack_28 + 1;
        iVar4 = iVar4 + 0x200;
      } while (uStack_28 < DAT_00635740);
    }
    iVar4 = DAT_00635738 + DAT_00635748;
    if (iVar4 != 0) {
      iVar5 = 0;
      do {
        iVar2 = iVar5 + DAT_0063573c;
        if ((((DAT_004d2d48 & *(uint *)(iVar5 + 0x34 + DAT_0063573c)) != 0) &&
            (-1 < *(int *)(iVar2 + 0x6c))) && (iVar3 = __ftol(), 500 < iVar3)) {
          *(undefined4 *)(iVar2 + 0x60) = 0;
          *(undefined4 *)(iVar2 + 0x68) = 1;
          *(undefined4 *)(iVar2 + 0x6c) = 0xffffffff;
          *(undefined4 *)(iVar2 + 0x10c) = 1;
        }
        iVar5 = iVar5 + 0x200;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  uStack_28 = 0;
  if (DAT_00635750 != 0) {
    iStack_24 = 0;
    do {
      iVar4 = iStack_24 + DAT_00635754;
      uVar6 = *(uint *)(iVar4 + 0x34);
      if ((DAT_004d2d48 & uVar6) != 0) {
        if (((param_1 == 0) && (-1 < *(int *)(iVar4 + 0x6c))) && (iVar5 = __ftol(), 500 < iVar5)) {
          *(undefined4 *)(iVar4 + 0x60) = 0;
          *(undefined4 *)(iVar4 + 0x68) = 1;
          *(undefined4 *)(iVar4 + 0x6c) = 0xffffffff;
          *(undefined4 *)(iVar4 + 0x10c) = 1;
        }
        if ((uVar6 & 0x2000) == 0) {
          if (((param_1 == 0) && (*(int *)(iVar4 + 0x10c) == 0)) && (*(int *)(iVar4 + 0xf8) != 0)) {
            iVar5 = thunk_FUN_00413dd0(*(undefined4 *)(iVar4 + 0x18c),*(undefined4 *)(iVar4 + 0x104)
                                      );
            if (*(int *)(iVar4 + 0x8c) == 0) {
              iVar2 = *(int *)(iVar4 + 0x100) + 1;
              *(int *)(iVar4 + 0x100) = iVar2;
              if (iVar2 == iVar5) {
                *(undefined4 *)(iVar4 + 0x110) = 1;
                *(undefined4 *)(iVar4 + 0x100) = 0;
              }
            }
            else if (*(int *)(iVar4 + 0x100) == 0) {
              *(undefined4 *)(iVar4 + 0x110) = 1;
              *(int *)(iVar4 + 0x100) = iVar5 + -1;
            }
            else {
              *(int *)(iVar4 + 0x100) = *(int *)(iVar4 + 0x100) + -1;
            }
            if (*(int *)(iVar4 + 400) != 0) {
              fStack_c = (*(float *)(iVar4 + 0x10) + *(float *)(iVar4 + 4)) * _DAT_004c714c;
              fStack_8 = (*(float *)(iVar4 + 8) + *(float *)(iVar4 + 0x14)) * _DAT_004c714c;
              fStack_4 = (*(float *)(iVar4 + 0xc) + *(float *)(iVar4 + 0x18)) * _DAT_004c714c;
              thunk_FUN_0045ada0(*(int *)(iVar4 + 400),&fStack_c,*(undefined4 *)(iVar4 + 0x104),
                                 (float)*(uint *)(iVar4 + 0x100),0,0,0,0);
            }
          }
        }
        else {
          thunk_FUN_0042c9f0(*(undefined4 *)(iVar4 + 0x19c),param_1);
        }
      }
      uStack_28 = uStack_28 + 1;
      iStack_24 = iStack_24 + 0x200;
    } while (uStack_28 < DAT_00635750);
  }
  if ((param_1 == 0) && (uVar6 = 0, DAT_00635798 != 0)) {
    iVar5 = 0;
    iVar4 = DAT_00635794;
    do {
      if (((DAT_004d2d48 & *(uint *)(iVar5 + 0x34 + iVar4)) != 0) &&
         (*(int *)(iVar5 + 0x1a8 + iVar4) != 0)) {
        fStack_c = (*(float *)(iVar5 + 4 + iVar4) + *(float *)(iVar5 + 0x10 + iVar4)) *
                   _DAT_004c714c;
        fStack_8 = (*(float *)(iVar5 + 8 + iVar4) + *(float *)(iVar5 + 0x14 + iVar4)) *
                   _DAT_004c714c;
        fStack_4 = (*(float *)(iVar5 + 0xc + iVar4) + *(float *)(iVar5 + 0x18 + iVar4)) *
                   _DAT_004c714c;
        thunk_FUN_0049ea50(*(undefined4 *)(iVar5 + 0x1a0 + iVar4),&fStack_c,
                           *(undefined4 *)(iVar5 + 0x1ac + iVar4),
                           *(undefined4 *)(iVar5 + 0x1b0 + iVar4),0);
        iVar4 = DAT_00635794;
      }
      uVar6 = uVar6 + 1;
      iVar5 = iVar5 + 0x200;
    } while (uVar6 < DAT_00635798);
  }
  return;
}


