/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0048d6b0 FUN_0048d6b0
 * Signature and identifiers may be inferred. Body: 0048d6b0-0048dc4d
 * Decompiler message: 
 */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048d6b0(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  float *pfVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  float *pfVar8;
  float afStack_1dc [20];
  undefined4 uStack_18c;
  undefined4 uStack_188;
  float *pfStack_184;
  undefined4 uStack_180;
  float *pfStack_17c;
  float *pfStack_178;
  int iStack_174;
  float local_160 [12];
  float local_130 [37];
  undefined4 local_9c;
  float local_68 [26];
  
  local_160[2] = 1.26117e-44;
  local_160[7] = 1.26117e-44;
  local_160[8] = (float)DAT_005660a8;
  local_160[9] = (float)DAT_00569c94;
  local_160[0] = 0.0;
  local_160[1] = 0.0;
  local_160[3] = 0.0;
  local_160[4] = 9.80909e-45;
  local_160[5] = 1.54143e-44;
  local_160[6] = 0.0;
  local_130[0xc] = 22.0;
  local_130[0xd] = 0.0;
  local_130[0xe] = -26.0;
  local_130[0xf] = 0.0;
  local_130[0x10] = 0.0;
  local_130[0x11] = -10.0;
  local_130[0x12] = 22.0;
  local_130[0x13] = 0.0;
  local_130[0x14] = -26.0;
  local_130[0x15] = 30.0;
  local_130[0x16] = 0.0;
  local_130[0x17] = -26.0;
  local_130[0] = 0.0;
  local_130[1] = 0.0;
  local_130[2] = -10.0;
  local_130[3] = 22.0;
  local_130[4] = 0.0;
  local_130[5] = -24.0;
  local_130[6] = 0.0;
  local_130[7] = 0.0;
  local_130[8] = -10.0;
  local_130[9] = 0.0;
  local_130[10] = 0.0;
  local_130[0xb] = -10.0;
  local_160[10] = (float)DAT_00566220;
  local_160[0xb] = (float)DAT_00565930;
  if (((((uint)DAT_00566044 < 5) || (7 < (uint)DAT_00566044)) && (4 < (int)DAT_0057fdcc)) &&
     ((int)DAT_0057fdcc < 8)) {
    iStack_174 = CONCAT22((short)((uint)DAT_0057fdcc >> 0x10),DAT_00578d1c._2_2_);
    pfStack_178 = local_160;
    pfStack_17c = local_160;
    local_9c = 0x1c;
    local_160[0] = 8.0;
    local_160[1] = 0.0;
    local_160[2] = -10.0;
    uStack_180 = 0x48d81b;
    thunk_FUN_00466840();
    local_160[0] = local_160[0] + DAT_00578d24;
    uStack_180 = 0;
    local_160[1] = local_160[1] + DAT_00578d28;
    pfStack_184 = local_130 + 0x18;
    uStack_188 = 0x28;
    local_160[2] = local_160[2] + DAT_00578d2c;
    uStack_18c = 0x48d877;
    local_130[0x18] = local_160[0];
    local_130[0x19] = local_160[1];
    local_130[0x1a] = local_160[2];
    uVar2 = FUN_00477a10();
    *(undefined4 *)(*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0x90) * 4) = uVar2;
    iVar7 = *(int *)(param_1 + 0x90) + 1;
    *(int *)(param_1 + 0x90) = iVar7;
    if (0x3f < iVar7) {
      iVar7 = 0;
      do {
        iVar7 = iVar7 + 4;
        *(undefined4 *)(*(int *)(param_1 + 0xd0) + -4 + iVar7) =
             *(undefined4 *)(*(int *)(param_1 + 0xd0) + iVar7);
      } while (iVar7 < 0xfc);
      *(int *)(param_1 + 0x90) = *(int *)(param_1 + 0x90) + -1;
    }
    iStack_174 = CONCAT22((short)((uint)iVar7 >> 0x10),DAT_00578d1c._2_2_);
    pfStack_178 = local_160;
    pfStack_17c = local_160;
    local_160[0] = 22.0;
    local_160[1] = 0.0;
    local_160[2] = -20.0;
    uStack_180 = 0x48d8f1;
    thunk_FUN_00466840();
    local_160[0] = local_160[0] + DAT_00578d24;
    uStack_180 = 0;
    local_160[1] = local_160[1] + DAT_00578d28;
    pfStack_184 = local_130 + 0x18;
    uStack_188 = 0x28;
    local_160[2] = local_160[2] + DAT_00578d2c;
    uStack_18c = 0x48d94d;
    local_130[0x18] = local_160[0];
    local_130[0x19] = local_160[1];
    local_130[0x1a] = local_160[2];
    uVar2 = FUN_00477a10();
    *(undefined4 *)(*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0x90) * 4) = uVar2;
    iVar7 = *(int *)(param_1 + 0x90) + 1;
    *(int *)(param_1 + 0x90) = iVar7;
    if (0x3f < iVar7) {
      iVar7 = 0;
      do {
        iVar7 = iVar7 + 4;
        *(undefined4 *)(*(int *)(param_1 + 0xd0) + -4 + iVar7) =
             *(undefined4 *)(*(int *)(param_1 + 0xd0) + iVar7);
      } while (iVar7 < 0xfc);
      *(int *)(param_1 + 0x90) = *(int *)(param_1 + 0x90) + -1;
    }
    DAT_0057fdcc = 2.8026e-45;
    return;
  }
  DAT_0057fdcc = DAT_00566044;
  uVar3 = 0;
  while (DAT_00566044 != local_160[uVar3 + 8]) {
LAB_0048d9e9:
    if (DAT_0056604c == local_160[uVar3 + 8]) {
      if ((DAT_00566048 == local_160[uVar3]) && (DAT_005a95ac != local_160[uVar3]))
      goto LAB_0048daf0;
      if ((DAT_00566048 == local_160[uVar3 + 4]) && (DAT_005a95ac != local_160[uVar3 + 4]))
      goto LAB_0048dc38;
    }
    uVar3 = uVar3 + 1;
    if (3 < uVar3) {
      iVar7 = 0;
      if (*(int *)(param_1 + 0x90) < 1) {
        DAT_0057fdcc = DAT_00566044;
        return;
      }
      do {
        iVar1 = *(int *)(param_1 + 0xd0);
        iVar6 = *(int *)(iVar1 + iVar7 * 4);
        if ((&DAT_0058d5c0)[iVar6 * 0x38] != 0) {
          pfVar4 = (float *)(&DAT_0058d5c4 + iVar6 * 0xe0);
          pfVar8 = local_130 + 0x18;
          for (iVar5 = 0x1a; iVar5 != 0; iVar5 = iVar5 + -1) {
            *pfVar8 = *pfVar4;
            pfVar4 = pfVar4 + 1;
            pfVar8 = pfVar8 + 1;
          }
        }
        local_9c = 0x1b;
        iVar1 = *(int *)(iVar1 + iVar7 * 4);
        pfVar4 = local_130 + 0x18;
        pfVar8 = local_68;
        for (iVar6 = 0x1a; iVar6 != 0; iVar6 = iVar6 + -1) {
          *pfVar8 = *pfVar4;
          pfVar4 = pfVar4 + 1;
          pfVar8 = pfVar8 + 1;
        }
        if ((&DAT_0058d5c0)[iVar1 * 0x38] == 0) {
          pfStack_178 = (float *)s_chuj____i_004ddfb4;
          pfStack_17c = (float *)0x48daae;
          iStack_174 = iVar1;
          thunk_FUN_0042ebd0();
        }
        uVar2 = (&DAT_0058d610)[iVar1 * 0x38];
        pfVar4 = local_68;
        pfVar8 = (float *)(&DAT_0058d5c4 + iVar1 * 0xe0);
        for (iVar6 = 0x1a; iVar6 != 0; iVar6 = iVar6 + -1) {
          *pfVar8 = *pfVar4;
          pfVar4 = pfVar4 + 1;
          pfVar8 = pfVar8 + 1;
        }
        (&DAT_0058d610)[iVar1 * 0x38] = uVar2;
        iVar7 = iVar7 + 1;
      } while (iVar7 < *(int *)(param_1 + 0x90));
      return;
    }
  }
  if ((DAT_00566040 != local_160[uVar3]) || (DAT_005a95ac == local_160[uVar3])) {
    if ((DAT_00566040 != local_160[uVar3 + 4]) || (DAT_005a95ac == local_160[uVar3 + 4]))
    goto LAB_0048d9e9;
LAB_0048dc38:
    DAT_005a95ac = local_160[uVar3 + 4];
    pfVar4 = local_130 + uVar3 * 3 + 0xc;
    goto LAB_0048db01;
  }
LAB_0048daf0:
  DAT_005a95ac = local_160[uVar3];
  pfVar4 = local_130 + uVar3 * 3;
LAB_0048db01:
  local_160[0] = *pfVar4;
  pfStack_17c = local_160;
  local_160[1] = pfVar4[1];
  iStack_174 = CONCAT22((short)((uint)pfVar4[1] >> 0x10),DAT_00578d1c._2_2_);
  local_160[2] = pfVar4[2];
  pfStack_178 = local_160;
  uStack_180 = 0x48db2c;
  thunk_FUN_00466840();
  local_160[0] = local_160[0] + DAT_00578d24;
  local_9c = 0x1c;
  DAT_005a95b0 = 0x28;
  iStack_174 = 0;
  local_160[1] = local_160[1] + DAT_00578d28;
  local_130[0x18] = local_160[0];
  local_160[2] = local_160[2] + DAT_00578d2c;
  local_130[0x19] = local_160[1];
  local_130[0x1a] = local_160[2];
  pfVar4 = local_130 + 0x18;
  pfVar8 = afStack_1dc;
  for (iVar7 = 0x1a; iVar7 != 0; iVar7 = iVar7 + -1) {
    *pfVar8 = *pfVar4;
    pfVar4 = pfVar4 + 1;
    pfVar8 = pfVar8 + 1;
  }
  uVar2 = thunk_FUN_0048d500();
  *(undefined4 *)(*(int *)(param_1 + 0xd0) + *(int *)(param_1 + 0x90) * 4) = uVar2;
  iVar7 = *(int *)(param_1 + 0x90) + 1;
  *(int *)(param_1 + 0x90) = iVar7;
  if (0x3f < iVar7) {
    iVar7 = 0;
    do {
      iVar7 = iVar7 + 4;
      *(undefined4 *)(*(int *)(param_1 + 0xd0) + -4 + iVar7) =
           *(undefined4 *)(*(int *)(param_1 + 0xd0) + iVar7);
    } while (iVar7 < 0xfc);
    *(int *)(param_1 + 0x90) = *(int *)(param_1 + 0x90) + -1;
  }
  DAT_0057fdcc = DAT_00566044;
  _DAT_005aaf90 = DAT_00578d24;
  _DAT_005aaf94 = DAT_00578d28;
  _DAT_005aaf98 = DAT_00578d2c;
  return;
}

