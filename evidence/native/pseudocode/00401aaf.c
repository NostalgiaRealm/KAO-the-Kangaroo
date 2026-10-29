// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401aaf

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0041a680(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  float *pfVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  
  if (param_1 == 0) {
    (*DAT_005ccda8)(0x11,0);
    (*DAT_005ccda8)(5,0);
    uVar5 = 0;
    if (DAT_0063578c != 0) {
      iVar6 = 0;
      do {
        iVar7 = DAT_00635790 + iVar6;
        if (((*(char *)(DAT_00635790 + 0x29 + iVar6) != '\0') &&
            ((DAT_004d2d48 & *(uint *)(iVar7 + 0xc)) != 0)) && (*(char *)(iVar7 + 0x2a) == '\0')) {
          iVar1 = *(int *)(iVar7 + 0x10);
          if (*(int *)(&DAT_00522e38 + iVar1 * 0x18) == 0) {
            thunk_FUN_00419de0(iVar7,iVar1,0xff,0,0);
          }
          else if (*(int *)(&DAT_00522e38 + iVar1 * 0x18) == 1) {
            uVar2 = thunk_FUN_00454550(*(undefined4 *)(&DAT_00522e44 + iVar1 * 0x18),
                                       DAT_00557d3c >> 2);
            thunk_FUN_004441e0(iVar7,0,0,*(undefined4 *)(&DAT_00522e3c + iVar1 * 0x18),
                               *(undefined4 *)(&DAT_00522e40 + iVar1 * 0x18),uVar2,0xffffffff);
          }
          if (*(char *)(iVar7 + 0x28) != '\0') {
            uVar2 = *(undefined4 *)(iVar7 + 0x24);
            iVar1 = *(int *)(iVar7 + 0x10);
            if (*(int *)(&DAT_00522e38 + iVar1 * 0x18) == 0) {
              thunk_FUN_00419de0(iVar7,iVar1,0xff,1,uVar2);
            }
            else if (*(int *)(&DAT_00522e38 + iVar1 * 0x18) == 1) {
              uVar3 = thunk_FUN_00454550(*(undefined4 *)(&DAT_00522e44 + iVar1 * 0x18),
                                         DAT_00557d3c >> 2);
              thunk_FUN_004441e0(iVar7,1,uVar2,*(undefined4 *)(&DAT_00522e3c + iVar1 * 0x18),
                                 *(undefined4 *)(&DAT_00522e40 + iVar1 * 0x18),uVar3,0xffffffff);
            }
          }
        }
        uVar5 = uVar5 + 1;
        iVar6 = iVar6 + 0x30;
      } while (uVar5 < DAT_0063578c);
    }
    iVar6 = DAT_00523628;
    if (DAT_00523641 != '\0') {
      if (*(int *)(&DAT_00522e38 + DAT_00523628 * 0x18) == 0) {
        thunk_FUN_00419de0(&DAT_00523618,DAT_00523628,0xff,0,0);
      }
      else if (*(int *)(&DAT_00522e38 + DAT_00523628 * 0x18) == 1) {
        uVar2 = thunk_FUN_00454550(*(undefined4 *)(&DAT_00522e44 + DAT_00523628 * 0x18),
                                   DAT_00557d3c >> 2);
        thunk_FUN_004441e0(&DAT_00523618,0,0,*(undefined4 *)(&DAT_00522e3c + iVar6 * 0x18),
                           *(undefined4 *)(&DAT_00522e40 + iVar6 * 0x18),uVar2,0xffffffff);
      }
      uVar2 = DAT_0052363c;
      iVar6 = DAT_00523628;
      if (DAT_00523640 != '\0') {
        if (*(int *)(&DAT_00522e38 + DAT_00523628 * 0x18) == 0) {
          thunk_FUN_00419de0(&DAT_00523618,DAT_00523628,0xff,1,DAT_0052363c);
        }
        else if (*(int *)(&DAT_00522e38 + DAT_00523628 * 0x18) == 1) {
          uVar3 = thunk_FUN_00454550(*(undefined4 *)(&DAT_00522e44 + DAT_00523628 * 0x18),
                                     DAT_00557d3c >> 2);
          thunk_FUN_004441e0(&DAT_00523618,1,uVar2,*(undefined4 *)(&DAT_00522e3c + iVar6 * 0x18),
                             *(undefined4 *)(&DAT_00522e40 + iVar6 * 0x18),uVar3,0xffffffff);
          (*DAT_005ccda8)(0x11,1);
          thunk_FUN_0041a250();
          thunk_FUN_0041a410();
          return;
        }
      }
    }
    (*DAT_005ccda8)(0x11,1);
    thunk_FUN_0041a250();
    thunk_FUN_0041a410();
    return;
  }
  (*DAT_005ccda8)(5,2);
  uVar5 = 0;
  if (DAT_0063578c != 0) {
    iVar7 = 0;
    iVar6 = DAT_00635790;
    do {
      if ((((*(char *)(iVar7 + 0x29 + iVar6) != '\0') && (*(char *)(iVar7 + 0x2b + iVar6) == '\0'))
          && ((DAT_004d2d48 & *(uint *)(iVar7 + 0xc + iVar6)) != 0)) &&
         (*(char *)(iVar7 + 0x2a + iVar6) == '\0')) {
        uVar8 = 0;
        if (0 < iVar7) {
          pfVar4 = (float *)(iVar6 + 0x1c);
          do {
            if (((*(char *)((int)pfVar4 + 0xd) != '\0') && (*(char *)((int)pfVar4 + 0xf) == '\0'))
               && ((ABS(pfVar4[-2] - *(float *)(iVar7 + 0x14 + iVar6)) <= (float)_DAT_004c7420 &&
                   ((ABS(pfVar4[-1] - *(float *)(iVar7 + 0x18 + iVar6)) <= (float)_DAT_004c7420 &&
                    (ABS(*pfVar4 - *(float *)(iVar7 + 0x1c + iVar6)) <= (float)_DAT_004c7420))))))
            break;
            uVar8 = uVar8 + 1;
            pfVar4 = pfVar4 + 0xc;
          } while ((int)uVar8 < (int)uVar5);
        }
        if (uVar8 == uVar5) {
          thunk_FUN_00419fc0(iVar7 + 0x14 + iVar6,*(undefined4 *)(iVar7 + 0x10 + iVar6));
          iVar6 = DAT_00635790;
        }
      }
      uVar5 = uVar5 + 1;
      iVar7 = iVar7 + 0x30;
    } while (uVar5 < DAT_0063578c);
  }
  if ((DAT_00523641 != '\0') && (DAT_00523643 == '\0')) {
    thunk_FUN_00419fc0(&DAT_0052362c,DAT_00523628);
  }
  thunk_FUN_0041a250();
  thunk_FUN_0041a410();
  return;
}


