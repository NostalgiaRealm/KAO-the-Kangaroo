// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004222c0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004222c0(uint *param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  uint uVar5;
  float *pfVar6;
  int local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  if (param_2 != 0) {
    local_1c = param_2;
    do {
      if ((((DAT_005238d8 & *param_1) == 0) &&
          (iVar4 = thunk_FUN_00421c00(&local_c,&DAT_005238ec,&DAT_00523914,param_1 + 1), iVar4 != 0)
          ) && (SQRT((local_c - _DAT_005238ec) * (local_c - _DAT_005238ec) +
                     (local_8 - _DAT_005238f0) * (local_8 - _DAT_005238f0) +
                     (local_4 - _DAT_005238f4) * (local_4 - _DAT_005238f4)) <= _DAT_005238e8)) {
        pfVar6 = (float *)param_1[0x13];
        uVar5 = 0;
        if (param_1[0x16] != 0) {
          do {
            if ((*(byte *)((int)pfVar6 + 0x19) & 0x40) == 0) {
              fVar3 = _DAT_005238ec * *pfVar6 +
                      _DAT_005238f0 * pfVar6[1] + _DAT_005238f4 * pfVar6[2] + pfVar6[3];
              fVar1 = _DAT_00523914 * *pfVar6 +
                      _DAT_00523918 * pfVar6[1] + _DAT_0052391c * pfVar6[2] + pfVar6[3];
              if (((((float)_DAT_004c7280 < fVar3) && (fVar1 < (float)_DAT_004c7280)) ||
                  ((fVar3 < (float)_DAT_004c7280 && ((float)_DAT_004c7280 < fVar1)))) &&
                 (fVar3 = fVar3 / (fVar3 - fVar1), fVar3 < _DAT_00523920)) {
                local_18 = (_DAT_00523914 - _DAT_005238ec) * fVar3 + _DAT_005238ec;
                local_14 = (_DAT_00523918 - _DAT_005238f0) * fVar3 + _DAT_005238f0;
                local_10 = (_DAT_0052391c - _DAT_005238f4) * fVar3 + _DAT_005238f4;
                fVar1 = ABS(*pfVar6);
                fVar2 = ABS(pfVar6[1]);
                if ((fVar1 < fVar2) || (fVar1 < ABS(pfVar6[2]))) {
                  if ((fVar2 < ABS(pfVar6[2])) || (fVar2 < fVar1)) {
                    iVar4 = 2;
                  }
                  else {
                    iVar4 = 1;
                  }
                }
                else {
                  iVar4 = 0;
                }
                iVar4 = FUN_00422630(pfVar6,&local_18,(&DAT_004cf63c)[iVar4 * 2],
                                     (&DAT_004cf640)[iVar4 * 2],
                                     (float)_DAT_004c7280 <= pfVar6[iVar4],param_1[0xe]);
                if (iVar4 != 0) {
                  _DAT_005238e8 = _DAT_005238f8 * fVar3;
                  DAT_005238dc = local_18;
                  DAT_005238e0 = local_14;
                  DAT_005238e4 = local_10;
                  _DAT_00523920 = fVar3;
                  DAT_00523924 = pfVar6;
                }
              }
              pfVar6 = pfVar6 + 8;
            }
            uVar5 = uVar5 + 1;
          } while (uVar5 < param_1[0x16]);
        }
      }
      param_1 = param_1 + 0x80;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  return;
}


