/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004029c3 thunk_FUN_00414bd0
 * Signature and identifiers may be inferred. Body: 004029c3-004029c7
 * Decompiler message: 
 */

void thunk_FUN_00414bd0(int param_1,uint param_2,byte param_3,uint param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  float *pfVar6;
  byte *pbVar7;
  int iStack_18c;
  float fStack_180;
  undefined4 uStack_17c;
  undefined4 uStack_178;
  undefined4 uStack_174;
  undefined4 uStack_170;
  undefined4 uStack_16c;
  undefined1 uStack_168;
  undefined1 uStack_167;
  undefined1 uStack_166;
  byte bStack_165;
  int iStack_164;
  undefined4 uStack_160;
  undefined4 uStack_15c;
  undefined4 uStack_158;
  undefined4 uStack_154;
  undefined4 uStack_150;
  undefined4 uStack_14c;
  undefined1 uStack_148;
  undefined1 uStack_147;
  undefined1 uStack_146;
  byte bStack_145;
  int iStack_144;
  undefined4 uStack_140;
  undefined4 uStack_13c;
  undefined4 uStack_138;
  undefined4 uStack_134;
  undefined4 uStack_130;
  undefined4 uStack_12c;
  undefined1 uStack_128;
  undefined1 uStack_127;
  undefined1 uStack_126;
  byte bStack_125;
  int iStack_124;
  float afStack_100 [64];
  
  uVar1 = *(uint *)(param_1 + 0xa0);
  if (param_2 != 0) {
    param_2 = 1;
  }
  iVar2 = *(int *)(param_1 + 0x18);
  iStack_18c = 0;
  if (0 < *(int *)(param_1 + 8)) {
    pbVar7 = (byte *)(*(int *)(param_1 + 0x1c) + 0xe);
    do {
      bStack_165 = param_3;
      if (*pbVar7 != 0xff) {
        bStack_165 = (byte)(((uint)*pbVar7 * (uint)param_3) / 0xff);
      }
      uVar3 = ~param_4;
      if (bStack_165 != 0xff) {
        uVar3 = uVar3 >> 1;
      }
      if ((uVar3 & 1) == 0) {
        iStack_164 = (uint)*(ushort *)(pbVar7 + -0xe) * 0x20 + iVar2;
        fStack_180 = *(float *)(iStack_164 + 0x10);
        uStack_17c = *(undefined4 *)(iStack_164 + 0x14);
        uStack_178 = *(undefined4 *)(iStack_164 + 8);
        uStack_174 = *(undefined4 *)(iStack_164 + 0xc);
        uStack_166 = *(undefined1 *)(iStack_164 + 0x1e);
        uStack_167 = *(undefined1 *)(iStack_164 + 0x1d);
        uStack_168 = *(undefined1 *)(iStack_164 + 0x1c);
        uVar3 = (uint)*(byte *)(param_1 + 0xa9);
        uVar5 = (uint)*(byte *)(param_1 + 0xaa);
        uStack_170 = (&DAT_00522154)[pbVar7[-0xc] + uVar3];
        uStack_16c = (&DAT_00522154)[pbVar7[-0xb] + uVar5];
        iStack_144 = (uint)*(ushort *)(pbVar7 + -10) * 0x20 + iVar2;
        uStack_160 = *(undefined4 *)(iStack_144 + 0x10);
        uStack_15c = *(undefined4 *)(iStack_144 + 0x14);
        uStack_158 = *(undefined4 *)(iStack_144 + 8);
        uStack_154 = *(undefined4 *)(iStack_144 + 0xc);
        uStack_146 = *(undefined1 *)(iStack_144 + 0x1e);
        uStack_147 = *(undefined1 *)(iStack_144 + 0x1d);
        uStack_148 = *(undefined1 *)(iStack_144 + 0x1c);
        bStack_145 = bStack_165;
        uStack_150 = (&DAT_00522154)[pbVar7[-8] + uVar3];
        uStack_14c = (&DAT_00522154)[pbVar7[-7] + uVar5];
        iStack_124 = (uint)*(ushort *)(pbVar7 + -6) * 0x20 + iVar2;
        uStack_140 = *(undefined4 *)(iStack_124 + 0x10);
        uStack_13c = *(undefined4 *)(iStack_124 + 0x14);
        uStack_138 = *(undefined4 *)(iStack_124 + 8);
        uStack_134 = *(undefined4 *)(iStack_124 + 0xc);
        uStack_126 = *(undefined1 *)(iStack_124 + 0x1e);
        uStack_127 = *(undefined1 *)(iStack_124 + 0x1d);
        bStack_125 = bStack_165;
        uStack_128 = *(undefined1 *)(iStack_124 + 0x1c);
        uStack_130 = (&DAT_00522154)[pbVar7[-4] + uVar3];
        uStack_12c = (&DAT_00522154)[pbVar7[-3] + uVar5];
        if ((*(uint *)(iStack_164 + 0x18) & *(uint *)(iStack_144 + 0x18) &
            *(uint *)(iStack_124 + 0x18)) == 0) {
          if (((*(uint *)(iStack_164 + 0x18) | *(uint *)(iStack_144 + 0x18) |
               *(uint *)(iStack_124 + 0x18)) & 0x10) == 0) {
            pfVar6 = &fStack_180;
            iVar4 = 3;
          }
          else {
            pfVar6 = afStack_100;
            iVar4 = thunk_FUN_00495520(afStack_100,&fStack_180,3,1);
            if (iVar4 == 0) goto LAB_00414eb3;
          }
          if (((uVar1 & 1) == 0) && ((pbVar7[-2] & 1) == 0)) {
            if ((*pfVar6 - pfVar6[8]) * (pfVar6[0x11] - pfVar6[9]) <
                (pfVar6[8] - pfVar6[0x10]) * (pfVar6[9] - pfVar6[1]) == param_2) {
              thunk_FUN_00439550(pfVar6,iVar4);
              DAT_00632c94 = DAT_00632c94 + -2 + iVar4;
            }
          }
          else {
            thunk_FUN_00439550(pfVar6,iVar4);
            DAT_00632c94 = DAT_00632c94 + -2 + iVar4;
          }
        }
      }
LAB_00414eb3:
      iStack_18c = iStack_18c + 1;
      pbVar7 = pbVar7 + 0x10;
    } while (iStack_18c < *(int *)(param_1 + 8));
  }
  return;
}

