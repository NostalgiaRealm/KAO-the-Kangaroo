/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00425820 FUN_00425820
 * Signature and identifiers may be inferred. Body: 00425820-00425de8
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00425820(float param_1,float param_2,float *param_3,float *param_4,float param_5,
                 float param_6,undefined1 param_7,undefined1 param_8)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  float *pfVar6;
  float *pfVar7;
  uint uVar8;
  float *pfVar9;
  float *pfVar10;
  uint local_44;
  float local_40;
  float local_30 [4];
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  if ((*(ushort *)((int)param_1 + 0x18) & 0x4000) != 0) {
    return false;
  }
  if ((*(ushort *)((int)param_1 + 0x18) & 0x40) == 0) {
    pfVar6 = (float *)((uint)*(ushort *)((int)param_1 + 0x10) * 0x10 + (int)param_2);
    pfVar7 = (float *)((uint)*(ushort *)((int)param_1 + 0x12) * 0x10 + (int)param_2);
    pfVar9 = (float *)((uint)*(ushort *)((int)param_1 + 0x14) * 0x10 + (int)param_2);
    if (((((((*pfVar6 < DAT_00523e8c) && (*pfVar7 < DAT_00523e8c)) && (*pfVar9 < DAT_00523e8c)) ||
          (((DAT_00523e80 < *pfVar6 && (DAT_00523e80 < *pfVar7)) && (DAT_00523e80 < *pfVar9)))) ||
         (((pfVar6[1] < DAT_00523e90 && (pfVar7[1] < DAT_00523e90)) && (pfVar9[1] < DAT_00523e90))))
        || ((((DAT_00523e84 < pfVar6[1] && (DAT_00523e84 < pfVar7[1])) && (DAT_00523e84 < pfVar9[1])
             ) || (((pfVar6[2] < DAT_00523e94 && (pfVar7[2] < DAT_00523e94)) &&
                   (pfVar9[2] < DAT_00523e94)))))) ||
       (((DAT_00523e88 < pfVar6[2] && (DAT_00523e88 < pfVar7[2])) && (DAT_00523e88 < pfVar9[2])))) {
      return false;
    }
    local_44 = 3;
    local_30[0] = *pfVar6;
    local_30[1] = pfVar6[1];
    local_30[2] = pfVar6[2];
    local_30[3] = *pfVar7;
    local_20 = pfVar7[1];
    local_1c = pfVar7[2];
    local_18 = *pfVar9;
    local_14 = pfVar9[1];
    local_10 = pfVar9[2];
  }
  else {
    pfVar6 = (float *)((uint)*(ushort *)((int)param_1 + 0x10) * 0x10 + (int)param_2);
    pfVar7 = (float *)((uint)*(ushort *)((int)param_1 + 0x12) * 0x10 + (int)param_2);
    pfVar9 = (float *)((uint)*(ushort *)((int)param_1 + 0x14) * 0x10 + (int)param_2);
    pfVar10 = (float *)((uint)*(ushort *)((int)param_1 + 0x16) * 0x10 + (int)param_2);
    if (((((((*pfVar6 < DAT_00523e8c) && (*pfVar7 < DAT_00523e8c)) && (*pfVar9 < DAT_00523e8c)) &&
          (*pfVar10 < DAT_00523e8c)) ||
         (((DAT_00523e80 < *pfVar6 && (DAT_00523e80 < *pfVar7)) &&
          ((DAT_00523e80 < *pfVar9 && (DAT_00523e80 < *pfVar10)))))) ||
        ((((pfVar6[1] < DAT_00523e90 && (pfVar7[1] < DAT_00523e90)) &&
          ((pfVar9[1] < DAT_00523e90 && (pfVar10[1] < DAT_00523e90)))) ||
         (((((DAT_00523e84 < pfVar6[1] && (DAT_00523e84 < pfVar7[1])) && (DAT_00523e84 < pfVar9[1]))
           && (DAT_00523e84 < pfVar10[1])) ||
          (((pfVar6[2] < DAT_00523e94 && (pfVar7[2] < DAT_00523e94)) &&
           ((pfVar9[2] < DAT_00523e94 && (pfVar10[2] < DAT_00523e94)))))))))) ||
       (((DAT_00523e88 < pfVar6[2] && (DAT_00523e88 < pfVar7[2])) &&
        ((DAT_00523e88 < pfVar9[2] && (DAT_00523e88 < pfVar10[2])))))) {
      return false;
    }
    local_44 = 4;
    local_30[0] = *pfVar6;
    local_30[1] = pfVar6[1];
    local_30[2] = pfVar6[2];
    local_30[3] = *pfVar7;
    local_20 = pfVar7[1];
    local_1c = pfVar7[2];
    local_18 = *pfVar9;
    local_14 = pfVar9[1];
    local_10 = pfVar9[2];
    local_c = *pfVar10;
    local_8 = pfVar10[1];
    local_4 = pfVar10[2];
  }
  uVar8 = 0;
  local_40 = 0.0;
  if (local_44 != 0) {
    pfVar6 = local_30 + 2;
    do {
      if (uVar8 == local_44 - 1) {
        iVar5 = 0;
      }
      else {
        iVar5 = uVar8 + 1;
      }
      fVar1 = (*pfVar6 - local_30[iVar5 * 3 + 2]) * param_3[1] -
              (pfVar6[-1] - local_30[iVar5 * 3 + 1]) * param_3[2];
      fVar2 = (pfVar6[-2] - local_30[iVar5 * 3]) * param_3[2] -
              (*pfVar6 - local_30[iVar5 * 3 + 2]) * *param_3;
      fVar3 = (pfVar6[-1] - local_30[iVar5 * 3 + 1]) * *param_3 -
              (pfVar6[-2] - local_30[iVar5 * 3]) * param_3[1];
      fVar4 = SQRT(fVar3 * fVar3 + fVar2 * fVar2 + fVar1 * fVar1);
      if (0.0 < fVar4) {
        fVar4 = 1.0 / fVar4;
        fVar1 = fVar4 * fVar1;
        fVar2 = fVar4 * fVar2;
        fVar3 = fVar4 * fVar3;
      }
      fVar1 = fVar3 * param_4[2] + fVar2 * param_4[1] + fVar1 * *param_4 +
              -(fVar3 * *pfVar6 + fVar2 * pfVar6[-1] + fVar1 * pfVar6[-2]);
      if (param_5 <= fVar1) {
        return false;
      }
      if (0.0 < fVar1) {
        iVar5 = thunk_FUN_004920f0(pfVar6 + -2,local_30 + iVar5 * 3,param_4,param_5);
        if (iVar5 == 0) {
          return false;
        }
        fVar1 = SQRT(_DAT_00523ed4 - fVar1 * fVar1) - _DAT_00523ed8;
        if (local_40 < fVar1) {
          local_40 = fVar1;
        }
      }
      uVar8 = uVar8 + 1;
      pfVar6 = pfVar6 + 3;
    } while (uVar8 < local_44);
  }
  DAT_00523e7c[4] = param_1;
  DAT_00523e7c[5] = param_2;
  pfVar6 = DAT_00523e7c;
  *DAT_00523e7c = *param_3;
  pfVar6[1] = param_3[1];
  pfVar6[2] = param_3[2];
  pfVar6[3] = param_3[3];
  DAT_00523e7c[6] = param_6;
  *(undefined1 *)(DAT_00523e7c + 7) = param_7;
  *(undefined1 *)((int)DAT_00523e7c + 0x1d) = param_8;
  DAT_00523ea8 = DAT_00523ea8 + 1;
  DAT_00523e7c = DAT_00523e7c + 9;
  return DAT_00523ea8 == DAT_00523eac;
}

