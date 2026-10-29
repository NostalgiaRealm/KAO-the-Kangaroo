/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00497900 FUN_00497900
 * Signature and identifiers may be inferred. Body: 00497900-00497c5b
 * Decompiler message: 
 */

void FUN_00497900(int param_1,int param_2)

{
  uint uVar1;
  undefined4 uVar2;
  float *pfVar3;
  int iVar4;
  float *pfVar5;
  ushort *puVar6;
  uint *puVar7;
  float local_1a0;
  float local_19c;
  float local_198;
  float local_194;
  float local_190;
  float local_18c;
  int local_188;
  uint uStack_184;
  float fStack_180;
  undefined4 uStack_17c;
  undefined4 uStack_178;
  undefined4 uStack_174;
  undefined4 uStack_170;
  undefined4 uStack_16c;
  undefined4 uStack_168;
  int iStack_164;
  undefined4 uStack_160;
  undefined4 uStack_15c;
  undefined4 uStack_158;
  undefined4 uStack_154;
  undefined4 uStack_150;
  undefined4 uStack_14c;
  undefined4 uStack_148;
  int iStack_144;
  undefined4 uStack_140;
  undefined4 uStack_13c;
  undefined4 uStack_138;
  undefined4 uStack_134;
  undefined4 uStack_130;
  undefined4 uStack_12c;
  undefined4 uStack_128;
  int iStack_124;
  float afStack_100 [64];
  
  if (param_2 != 0) {
    puVar7 = (uint *)(param_1 + 0xc);
    local_188 = param_2;
    do {
      if ((*(byte *)((int)puVar7 + 0x15) & 1) != 0) {
        DAT_00632cd0 = DAT_00632cd0 + 1;
        pfVar5 = (float *)puVar7[3];
        local_1a0 = *pfVar5;
        local_19c = pfVar5[1];
        local_198 = pfVar5[2];
        local_194 = *pfVar5;
        local_190 = pfVar5[1];
        local_18c = pfVar5[2];
        if (1 < *puVar7) {
          iVar4 = *puVar7 - 1;
          do {
            pfVar3 = pfVar5 + 4;
            if (*pfVar3 <= local_1a0) {
              local_1a0 = *pfVar3;
            }
            if (pfVar5[5] <= local_19c) {
              local_19c = pfVar5[5];
            }
            if (pfVar5[6] <= local_198) {
              local_198 = pfVar5[6];
            }
            if (local_194 <= *pfVar3) {
              local_194 = *pfVar3;
            }
            if (local_190 <= pfVar5[5]) {
              local_190 = pfVar5[5];
            }
            if (local_18c <= pfVar5[6]) {
              local_18c = pfVar5[6];
            }
            iVar4 = iVar4 + -1;
            pfVar5 = pfVar3;
          } while (iVar4 != 0);
        }
        iVar4 = thunk_FUN_004a5be0(&local_1a0);
        if (iVar4 != 0) {
          (*DAT_005ccda8)(5,(char)puVar7[5]);
          (*DAT_005ccda8)(3,puVar7[-1]);
          thunk_FUN_00494f00(puVar7[4],puVar7[3],&DAT_0057d728,*puVar7);
          puVar6 = (ushort *)puVar7[2];
          uStack_184 = 0;
          if (puVar7[1] != 0) {
            do {
              uVar1 = puVar7[4];
              iStack_164 = (uint)*puVar6 * 0x20 + uVar1;
              fStack_180 = *(float *)(iStack_164 + 0x10);
              uStack_17c = *(undefined4 *)(iStack_164 + 0x14);
              uStack_178 = *(undefined4 *)(iStack_164 + 8);
              uStack_174 = *(undefined4 *)(iStack_164 + 0xc);
              uStack_168 = *(undefined4 *)((uint)*puVar6 * 0x10 + 0xc + puVar7[3]);
              uStack_170 = (&DAT_00522154)[(byte)puVar6[1]];
              uStack_16c = (&DAT_00522154)[*(byte *)((int)puVar6 + 3)];
              iStack_144 = (uint)puVar6[2] * 0x20 + uVar1;
              uStack_160 = *(undefined4 *)(iStack_144 + 0x10);
              uStack_15c = *(undefined4 *)(iStack_144 + 0x14);
              uStack_158 = *(undefined4 *)(iStack_144 + 8);
              uStack_154 = *(undefined4 *)(iStack_144 + 0xc);
              uStack_148 = *(undefined4 *)((uint)puVar6[2] * 0x10 + 0xc + puVar7[3]);
              uStack_150 = (&DAT_00522154)[(byte)puVar6[3]];
              uStack_14c = (&DAT_00522154)[*(byte *)((int)puVar6 + 7)];
              iStack_124 = (uint)puVar6[4] * 0x20 + uVar1;
              uStack_140 = *(undefined4 *)(iStack_124 + 0x10);
              uStack_13c = *(undefined4 *)(iStack_124 + 0x14);
              uStack_138 = *(undefined4 *)(iStack_124 + 8);
              uStack_134 = *(undefined4 *)(iStack_124 + 0xc);
              uStack_128 = *(undefined4 *)((uint)puVar6[4] * 0x10 + 0xc + puVar7[3]);
              uStack_130 = (&DAT_00522154)[(byte)puVar6[5]];
              uStack_12c = (&DAT_00522154)[*(byte *)((int)puVar6 + 0xb)];
              if ((*(uint *)(iStack_164 + 0x18) & *(uint *)(iStack_144 + 0x18) &
                  *(uint *)(iStack_124 + 0x18)) == 0) {
                if (((*(uint *)(iStack_164 + 0x18) | *(uint *)(iStack_144 + 0x18) |
                     *(uint *)(iStack_124 + 0x18)) & 0x10) == 0) {
                  pfVar5 = &fStack_180;
                  uVar2 = 3;
                }
                else {
                  pfVar5 = afStack_100;
                  uVar2 = thunk_FUN_00495520(afStack_100,&fStack_180,3,1);
                }
                if ((((*(byte *)((int)puVar7 + 0x15) & 4) != 0) || ((puVar6[6] & 1) != 0)) ||
                   ((pfVar5[9] - pfVar5[1]) * (pfVar5[8] - pfVar5[0x10]) <=
                    (*pfVar5 - pfVar5[8]) * (pfVar5[0x11] - pfVar5[9]))) {
                  thunk_FUN_00439550(pfVar5,uVar2);
                }
              }
              puVar6 = puVar6 + 8;
              uStack_184 = uStack_184 + 1;
            } while (uStack_184 < puVar7[1]);
          }
        }
      }
      puVar7 = puVar7 + 9;
      local_188 = local_188 + -1;
    } while (local_188 != 0);
  }
  return;
}

