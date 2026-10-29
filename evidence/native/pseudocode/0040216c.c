// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040216c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00418a20(uint param_1)

{
  float fVar1;
  ushort uVar2;
  uint uVar3;
  float *pfVar4;
  float *pfVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  undefined4 uVar9;
  float *pfVar10;
  float fStack_1e0;
  float fStack_1dc;
  float fStack_1d8;
  uint uStack_1d4;
  int iStack_1d0;
  float fStack_1cc;
  float fStack_1c8;
  float fStack_1c4;
  undefined1 auStack_1c0 [8];
  uint auStack_1b8 [12];
  uint uStack_188;
  uint uStack_168;
  uint uStack_148;
  float afStack_140 [6];
  uint auStack_128 [26];
  float afStack_c0 [16];
  float afStack_80 [16];
  undefined1 auStack_40 [64];
  
  thunk_FUN_0042cad0(auStack_40);
  uStack_1d4 = 0;
  if (DAT_00635784 != 0) {
    iStack_1d0 = 0;
    do {
      pfVar10 = (float *)(iStack_1d0 + DAT_00635788);
      if ((*(char *)(pfVar10 + 0x1f) != '\0') && ((DAT_004d2d48 & (uint)pfVar10[3]) != 0)) {
        if ((*(byte *)((int)pfVar10 + 0x51) & 0x80) == 0) {
          if (*(char *)((int)pfVar10 + 0x7e) == '\0') {
            uVar3 = 0;
          }
          else if (*(char *)((int)pfVar10 + 0x7e) == '\x01') {
            uVar3 = 1;
          }
          else {
            uVar3 = (uint)(*(char *)((int)pfVar10 + 0x7d) != -1);
          }
        }
        else {
          uVar3 = 0;
        }
        if (param_1 == uVar3) {
          if (pfVar10[0x1e] == 0.0) {
            fStack_1e0 = *pfVar10;
            fStack_1dc = pfVar10[1];
            fStack_1d8 = pfVar10[2];
          }
          else {
            iVar7 = *(int *)(*(int *)((int)pfVar10[0x1e] + 0xfc) + 0x4c);
            iVar6 = *(int *)((int)pfVar10[0x1e] + 0xfc);
            fStack_1e0 = (*pfVar10 - *(float *)(iVar7 + 4)) + *(float *)(iVar6 + 0x10);
            fStack_1dc = (pfVar10[1] - *(float *)(iVar7 + 8)) + *(float *)(iVar6 + 0x14);
            fStack_1d8 = (pfVar10[2] - *(float *)(iVar7 + 0xc)) + *(float *)(iVar6 + 0x18);
          }
          if (*(char *)((int)pfVar10 + 0x53) == '\0') {
            thunk_FUN_0042e7f0(&fStack_1cc,&fStack_1e0,&DAT_0057d728);
            if (_DAT_004c7134 <= fStack_1c4) {
              iVar7 = 0;
              if (*(char *)((int)pfVar10 + 0x52) != '\0') {
                pfVar5 = afStack_c0 + 1;
                pfVar4 = pfVar10 + 5;
                do {
                  iVar7 = iVar7 + 1;
                  pfVar5[-1] = fStack_1cc + pfVar4[-1];
                  *pfVar5 = fStack_1c8 + *pfVar4;
                  pfVar5[1] = fStack_1c4;
                  pfVar5 = pfVar5 + 4;
                  pfVar4 = pfVar4 + 2;
                } while (iVar7 < (int)(uint)*(byte *)((int)pfVar10 + 0x52));
              }
              goto LAB_00418c2e;
            }
          }
          else {
            uVar3 = (uint)*(byte *)((int)pfVar10 + 0x52);
            if (uVar3 != 0) {
              pfVar4 = afStack_80 + 1;
              pfVar5 = pfVar10 + 5;
              uVar8 = uVar3;
              do {
                fVar1 = *pfVar5;
                pfVar5 = pfVar5 + 2;
                pfVar4[-1] = fStack_1e0;
                *pfVar4 = fStack_1dc + fVar1;
                pfVar4[1] = fStack_1d8;
                pfVar4 = pfVar4 + 4;
                uVar8 = uVar8 - 1;
              } while (uVar8 != 0);
            }
            thunk_FUN_00494e60(afStack_c0,afStack_80,&DAT_0057d728,uVar3);
            iVar7 = 0;
            if (*(char *)((int)pfVar10 + 0x52) != '\0') {
              pfVar4 = afStack_c0;
              pfVar5 = pfVar10 + 4;
              do {
                *pfVar4 = *pfVar5 + *pfVar4;
                if (pfVar4[2] < _DAT_004c7134) break;
                iVar7 = iVar7 + 1;
                pfVar5 = pfVar5 + 2;
                pfVar4 = pfVar4 + 4;
              } while (iVar7 < (int)(uint)*(byte *)((int)pfVar10 + 0x52));
            }
            if ((int)(uint)*(byte *)((int)pfVar10 + 0x52) <= iVar7) {
LAB_00418c2e:
              thunk_FUN_00494f00(auStack_1c0,afStack_c0,auStack_40,
                                 *(undefined1 *)((int)pfVar10 + 0x52));
              uVar3 = uStack_168;
              if (*(char *)((int)pfVar10 + 0x52) != '\x03') {
                uVar3 = uStack_148 & uStack_168;
              }
              if ((uVar3 & uStack_188 & auStack_1b8[4]) == 0) {
                uVar2 = *(ushort *)(pfVar10 + 0x14);
                if ((uVar2 & 0x8000) == 0) {
                  uVar3 = (uint)*(byte *)((int)pfVar10 + 0x7d) << 0x18;
                  uVar8 = (uint)pfVar10[0x15] & 0xffffff;
                }
                else {
                  uVar3 = ((((uVar2 >> 10 & 0x1f) * 0xff) / 0x1f & 0xff | 0xffffff00) << 8 |
                          ((uVar2 >> 5 & 0x1f) * 0xff) / 0x1f & 0xff) << 8;
                  uVar8 = ((uVar2 & 0x1f) * 0xff) / 0x1f & 0xff;
                }
                iVar7 = 0;
                if (*(char *)((int)pfVar10 + 0x52) != '\0') {
                  pfVar5 = pfVar10 + 0xd;
                  iVar6 = 0;
                  do {
                    iVar7 = iVar7 + 1;
                    *(undefined4 *)((int)afStack_140 + iVar6) =
                         *(undefined4 *)((int)auStack_1b8 + iVar6 + 8);
                    *(undefined4 *)((int)afStack_140 + iVar6 + 4) =
                         *(undefined4 *)((int)auStack_1b8 + iVar6 + 0xc);
                    *(undefined4 *)((int)afStack_140 + iVar6 + 8) =
                         *(undefined4 *)((int)auStack_1b8 + iVar6);
                    *(undefined4 *)((int)afStack_140 + iVar6 + 0xc) =
                         *(undefined4 *)((int)auStack_1b8 + iVar6 + 4);
                    *(undefined1 **)((int)auStack_128 + iVar6 + 4) = auStack_1c0 + iVar6;
                    *(float *)((int)afStack_140 + iVar6 + 0x10) = pfVar5[-1];
                    *(float *)((int)afStack_140 + iVar6 + 0x14) = *pfVar5;
                    *(uint *)((int)auStack_128 + iVar6) = uVar3 | uVar8;
                    pfVar5 = pfVar5 + 2;
                    iVar6 = iVar6 + 0x20;
                  } while (iVar7 < (int)(uint)*(byte *)((int)pfVar10 + 0x52));
                }
                if ((*(ushort *)(pfVar10 + 0x14) & 0x8000) == 0) {
                  iVar7 = DAT_00635728 + (uint)*(ushort *)(pfVar10 + 0x14) * 0x24;
                  (*DAT_005ccda8)(5,*(undefined1 *)((int)pfVar10 + 0x7e));
                  if ((*(byte *)(iVar7 + 0xe) & 1) == 0) {
                    uVar9 = *(undefined4 *)(iVar7 + 0x10);
                  }
                  else {
                    uVar9 = thunk_FUN_00454550(iVar7 + 0x18,DAT_00557d3c >> 2);
                  }
                  if (-1 < *(int *)(iVar7 + 0x14)) {
                    thunk_FUN_00494c90(*(int *)(iVar7 + 0x14));
                  }
                }
                else {
                  (*DAT_005ccda8)(5,0);
                  uVar9 = 0;
                }
                (*DAT_005ccda8)(3,uVar9);
                thunk_FUN_00439550(afStack_140,*(undefined1 *)((int)pfVar10 + 0x52));
              }
            }
          }
        }
      }
      uStack_1d4 = uStack_1d4 + 1;
      iStack_1d0 = iStack_1d0 + 0x8c;
    } while (uStack_1d4 < DAT_00635784);
  }
  (*DAT_005ccda8)(5,0);
  return;
}


