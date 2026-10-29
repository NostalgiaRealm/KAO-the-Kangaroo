/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00424bb0 FUN_00424bb0
 * Signature and identifiers may be inferred. Body: 00424bb0-004250eb
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00424bb0(int param_1,int param_2,float *param_3)

{
  ushort uVar1;
  float fVar2;
  int iVar3;
  byte bVar4;
  float *pfVar5;
  uint uVar6;
  float *pfVar7;
  float *pfVar8;
  float *pfVar9;
  uint uVar10;
  int iVar11;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  iVar3 = DAT_00523d94;
  if ((*(ushort *)(param_1 + 0x18) & 0x4000) == 0) {
    if ((*(ushort *)(param_1 + 0x18) & 0x40) == 0) {
      pfVar5 = (float *)((uint)*(ushort *)(param_1 + 0x10) * 0x10 + param_2);
      pfVar7 = (float *)((uint)*(ushort *)(param_1 + 0x12) * 0x10 + param_2);
      pfVar8 = (float *)((uint)*(ushort *)(param_1 + 0x14) * 0x10 + param_2);
      if (((*pfVar5 < _DAT_00523974) && (*pfVar7 < _DAT_00523974)) && (*pfVar8 < _DAT_00523974)) {
        return 0;
      }
      if (((_DAT_00523968 < *pfVar5) && (_DAT_00523968 < *pfVar7)) && (_DAT_00523968 < *pfVar8)) {
        return 0;
      }
      if (((pfVar5[1] < _DAT_00523978) && (pfVar7[1] < _DAT_00523978)) &&
         (pfVar8[1] < _DAT_00523978)) {
        return 0;
      }
      if (((_DAT_0052396c < pfVar5[1]) && (_DAT_0052396c < pfVar7[1])) &&
         (_DAT_0052396c < pfVar8[1])) {
        return 0;
      }
      if (((pfVar5[2] < _DAT_0052397c) && (pfVar7[2] < _DAT_0052397c)) &&
         (pfVar8[2] < _DAT_0052397c)) {
        return 0;
      }
      if (((_DAT_00523970 < pfVar5[2]) && (_DAT_00523970 < pfVar7[2])) &&
         (_DAT_00523970 < pfVar8[2])) {
        return 0;
      }
      param_2 = 3;
      local_2c = pfVar5[1];
      local_28 = pfVar5[2];
      local_24 = *pfVar7;
      local_20 = pfVar7[1];
      local_1c = pfVar7[2];
      local_18 = *pfVar8;
      local_14 = pfVar8[1];
      local_10 = pfVar8[2];
    }
    else {
      pfVar5 = (float *)((uint)*(ushort *)(param_1 + 0x10) * 0x10 + param_2);
      pfVar7 = (float *)((uint)*(ushort *)(param_1 + 0x12) * 0x10 + param_2);
      pfVar8 = (float *)((uint)*(ushort *)(param_1 + 0x14) * 0x10 + param_2);
      pfVar9 = (float *)((uint)*(ushort *)(param_1 + 0x16) * 0x10 + param_2);
      if ((((*pfVar5 < _DAT_00523974) && (*pfVar7 < _DAT_00523974)) && (*pfVar8 < _DAT_00523974)) &&
         (*pfVar9 < _DAT_00523974)) {
        return 0;
      }
      if (((_DAT_00523968 < *pfVar5) && (_DAT_00523968 < *pfVar7)) &&
         ((_DAT_00523968 < *pfVar8 && (_DAT_00523968 < *pfVar9)))) {
        return 0;
      }
      if (((pfVar5[1] < _DAT_00523978) && (pfVar7[1] < _DAT_00523978)) &&
         ((pfVar8[1] < _DAT_00523978 && (pfVar9[1] < _DAT_00523978)))) {
        return 0;
      }
      if ((((_DAT_0052396c < pfVar5[1]) && (_DAT_0052396c < pfVar7[1])) &&
          (_DAT_0052396c < pfVar8[1])) && (_DAT_0052396c < pfVar9[1])) {
        return 0;
      }
      if (((pfVar5[2] < _DAT_0052397c) && (pfVar7[2] < _DAT_0052397c)) &&
         ((pfVar8[2] < _DAT_0052397c && (pfVar9[2] < _DAT_0052397c)))) {
        return 0;
      }
      if (((_DAT_00523970 < pfVar5[2]) && (_DAT_00523970 < pfVar7[2])) &&
         ((_DAT_00523970 < pfVar8[2] && (_DAT_00523970 < pfVar9[2])))) {
        return 0;
      }
      param_2 = 4;
      local_2c = pfVar5[1];
      local_28 = pfVar5[2];
      local_24 = *pfVar7;
      local_20 = pfVar7[1];
      local_1c = pfVar7[2];
      local_18 = *pfVar8;
      local_14 = pfVar8[1];
      local_10 = pfVar8[2];
      local_c = *pfVar9;
      local_8 = pfVar9[1];
      local_4 = pfVar9[2];
    }
    uVar10 = 0;
    uVar6 = 0;
    pfVar5 = *(float **)(DAT_00523d94 + 0x38);
    if (*(int *)(DAT_00523d94 + 0x44) != 0) {
      do {
        fVar2 = *pfVar5 * *param_3 + pfVar5[2] * param_3[2] + pfVar5[1] * param_3[1] + param_3[3];
        if (0.01 <= ABS(fVar2)) {
          if (0.0 <= fVar2) {
            (&DAT_00523994)[uVar6] = 4;
            uVar10 = uVar10 | 4;
          }
          else {
            (&DAT_00523994)[uVar6] = 1;
            uVar10 = uVar10 | 1;
          }
        }
        pfVar5 = pfVar5 + 4;
        uVar6 = uVar6 + 1;
      } while (uVar6 < *(uint *)(iVar3 + 0x44));
      if (uVar10 == 5) {
        pfVar5 = *(float **)(iVar3 + 0x4c);
        uVar6 = 0;
        if (*(uint *)(iVar3 + 0x58) != 0) {
          do {
            if (((uint)pfVar5[6] & 0x4000) == 0) {
              if (((uint)pfVar5[6] & 0x40) == 0) {
                uVar1 = *(ushort *)((int)pfVar5 + 0x12);
                bVar4 = (&DAT_00523994)[*(ushort *)(pfVar5 + 5)];
              }
              else {
                bVar4 = (&DAT_00523994)[*(ushort *)((int)pfVar5 + 0x16)] |
                        (&DAT_00523994)[*(ushort *)(pfVar5 + 5)];
                uVar1 = *(ushort *)((int)pfVar5 + 0x12);
              }
              if (((byte)(bVar4 | (&DAT_00523994)[uVar1] | (&DAT_00523994)[*(ushort *)(pfVar5 + 4)])
                   == 5) && (bVar4 = 0, param_2 != 0)) {
                pfVar7 = &local_2c;
                iVar11 = param_2;
                do {
                  fVar2 = *pfVar7 * pfVar5[1] + pfVar7[-1] * *pfVar5 + pfVar7[1] * pfVar5[2] +
                          pfVar5[3];
                  if (-0.01 <= fVar2) {
                    if (0.01 < fVar2) {
                      bVar4 = bVar4 | 4;
                    }
                  }
                  else {
                    bVar4 = bVar4 | 1;
                  }
                  pfVar7 = pfVar7 + 3;
                  iVar11 = iVar11 + -1;
                } while (iVar11 != 0);
                if (bVar4 == 5) {
                  return 1;
                }
              }
              pfVar5 = pfVar5 + 8;
            }
            uVar6 = uVar6 + 1;
          } while (uVar6 < *(uint *)(iVar3 + 0x58));
        }
      }
    }
  }
  return 0;
}

