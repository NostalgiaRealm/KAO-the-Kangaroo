/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00414bd0 FUN_00414bd0
 * Signature and identifiers may be inferred. Body: 00414bd0-00414edb
 * Decompiler message: 
 */

void FUN_00414bd0(int param_1,uint param_2,byte param_3,uint param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  float *pfVar6;
  byte *pbVar7;
  int local_18c;
  float local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined1 local_168;
  undefined1 local_167;
  undefined1 local_166;
  byte local_165;
  int local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined1 local_148;
  undefined1 local_147;
  undefined1 local_146;
  byte local_145;
  int local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined1 local_128;
  undefined1 local_127;
  undefined1 local_126;
  byte local_125;
  int local_124;
  float local_100 [64];
  
  uVar1 = *(uint *)(param_1 + 0xa0);
  if (param_2 != 0) {
    param_2 = 1;
  }
  iVar2 = *(int *)(param_1 + 0x18);
  local_18c = 0;
  if (0 < *(int *)(param_1 + 8)) {
    pbVar7 = (byte *)(*(int *)(param_1 + 0x1c) + 0xe);
    do {
      local_165 = param_3;
      if (*pbVar7 != 0xff) {
        local_165 = (byte)(((uint)*pbVar7 * (uint)param_3) / 0xff);
      }
      uVar3 = ~param_4;
      if (local_165 != 0xff) {
        uVar3 = uVar3 >> 1;
      }
      if ((uVar3 & 1) == 0) {
        local_164 = (uint)*(ushort *)(pbVar7 + -0xe) * 0x20 + iVar2;
        local_180 = *(float *)(local_164 + 0x10);
        local_17c = *(undefined4 *)(local_164 + 0x14);
        local_178 = *(undefined4 *)(local_164 + 8);
        local_174 = *(undefined4 *)(local_164 + 0xc);
        local_166 = *(undefined1 *)(local_164 + 0x1e);
        local_167 = *(undefined1 *)(local_164 + 0x1d);
        local_168 = *(undefined1 *)(local_164 + 0x1c);
        uVar3 = (uint)*(byte *)(param_1 + 0xa9);
        uVar5 = (uint)*(byte *)(param_1 + 0xaa);
        local_170 = (&DAT_00522154)[pbVar7[-0xc] + uVar3];
        local_16c = (&DAT_00522154)[pbVar7[-0xb] + uVar5];
        local_144 = (uint)*(ushort *)(pbVar7 + -10) * 0x20 + iVar2;
        local_160 = *(undefined4 *)(local_144 + 0x10);
        local_15c = *(undefined4 *)(local_144 + 0x14);
        local_158 = *(undefined4 *)(local_144 + 8);
        local_154 = *(undefined4 *)(local_144 + 0xc);
        local_146 = *(undefined1 *)(local_144 + 0x1e);
        local_147 = *(undefined1 *)(local_144 + 0x1d);
        local_148 = *(undefined1 *)(local_144 + 0x1c);
        local_145 = local_165;
        local_150 = (&DAT_00522154)[pbVar7[-8] + uVar3];
        local_14c = (&DAT_00522154)[pbVar7[-7] + uVar5];
        local_124 = (uint)*(ushort *)(pbVar7 + -6) * 0x20 + iVar2;
        local_140 = *(undefined4 *)(local_124 + 0x10);
        local_13c = *(undefined4 *)(local_124 + 0x14);
        local_138 = *(undefined4 *)(local_124 + 8);
        local_134 = *(undefined4 *)(local_124 + 0xc);
        local_126 = *(undefined1 *)(local_124 + 0x1e);
        local_127 = *(undefined1 *)(local_124 + 0x1d);
        local_125 = local_165;
        local_128 = *(undefined1 *)(local_124 + 0x1c);
        local_130 = (&DAT_00522154)[pbVar7[-4] + uVar3];
        local_12c = (&DAT_00522154)[pbVar7[-3] + uVar5];
        if ((*(uint *)(local_164 + 0x18) & *(uint *)(local_144 + 0x18) & *(uint *)(local_124 + 0x18)
            ) == 0) {
          if (((*(uint *)(local_164 + 0x18) | *(uint *)(local_144 + 0x18) |
               *(uint *)(local_124 + 0x18)) & 0x10) == 0) {
            pfVar6 = &local_180;
            iVar4 = 3;
          }
          else {
            pfVar6 = local_100;
            iVar4 = thunk_FUN_00495520(local_100,&local_180,3,1);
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
      local_18c = local_18c + 1;
      pbVar7 = pbVar7 + 0x10;
    } while (local_18c < *(int *)(param_1 + 8));
  }
  return;
}

