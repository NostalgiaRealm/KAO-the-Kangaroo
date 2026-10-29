// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00469ed0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00469ed0(float *param_1,float *param_2,int param_3)

{
  float fVar1;
  float fVar2;
  bool bVar3;
  bool bVar4;
  double dVar5;
  short sVar6;
  short sVar7;
  ushort uVar8;
  int iVar9;
  uint uVar10;
  float *pfVar11;
  uint uVar12;
  uint uVar13;
  ushort *puVar14;
  
  if (param_3 == 2) {
    DAT_00565fc8 = 1;
  }
  if ((param_1[6] == 0.0) || (iVar9 = *(int *)((int)param_1[6] + 0x80), iVar9 == 0)) {
    if ((*(byte *)((int)param_1[4] + 0x19) & 0x10) != 0) {
      iVar9 = 0x14;
      goto LAB_00469f0f;
    }
  }
  else {
LAB_00469f0f:
    iVar9 = thunk_FUN_00463690(0x8000,iVar9,0);
    if ((iVar9 != 0) && (*(int *)((int)param_1[6] + 0xf8) != 0)) {
      DAT_00565a2c = param_1[6];
    }
  }
  fVar1 = param_1[6];
  if ((fVar1 != 0.0) && ((*(uint *)((int)fVar1 + 0x34) & 0x8000) != 0)) {
    thunk_FUN_004ab700(fVar1,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0x8000,1);
  }
  if (param_3 == 1) {
    if ((((*(char *)((int)param_1 + 0x1d) == '\0') || (fVar1 = param_1[6], fVar1 == 0.0)) ||
        (DAT_00565aac != 0.0)) || ((DAT_00566bb4 == 0 || (DAT_00566198 == 0)))) {
      if ((DAT_00566b54 == DAT_00566b4c) && (DAT_00566b50 == 0)) {
        fpatan((float10)*param_2,(float10)param_2[2]);
        sVar6 = __ftol();
        sVar7 = sVar6 - DAT_00578d1c._2_2_;
        if ((sVar7 < 0x4000) && (0x2000 < sVar7)) {
          uVar8 = sVar6 + 0xc000;
        }
        else {
          uVar8 = DAT_00578d1c._2_2_;
          if ((-0x4000 < sVar7) && (sVar7 < -0x2000)) {
            uVar8 = sVar6 + 0x4000;
          }
        }
        sVar6 = uVar8 - DAT_00578d1c._2_2_;
        if (sVar6 < 1) {
          if (sVar6 < -0x400) {
            sVar6 = -0x400;
          }
        }
        else if (0x400 < sVar6) {
          DAT_00578d1c._2_2_ = DAT_00578d1c._2_2_ + 0x400;
          goto LAB_0046a1d7;
        }
        DAT_00578d1c._2_2_ = DAT_00578d1c._2_2_ + sVar6;
      }
    }
    else {
      fpatan(-(float10)param_1[2],(float10)*param_1);
      sVar6 = __ftol();
      sVar6 = -sVar6;
      uVar12 = (uint)DAT_00578d1c._2_2_;
      uVar10 = (ushort)(sVar6 + 0x8000U) - 0x4000 & 0xffff;
      if (uVar10 < uVar12) {
        uVar13 = uVar12 - uVar10;
        if (0x8000 < uVar13) {
          uVar13 = (uVar10 - uVar12) + 0x10000;
        }
      }
      else {
        uVar13 = uVar10 - uVar12;
        if (0x8000 < uVar13) {
          uVar13 = (uVar12 - uVar10) + 0x10000;
        }
      }
      if (uVar13 < 0x1000) {
        bVar3 = false;
        bVar4 = false;
        uVar8 = (ushort)(sVar6 + 0xc000U) >> 3;
        iVar9 = ((*(byte *)((int)param_1[4] + 0x18) & 0x40) >> 6) + 3;
        if (iVar9 != 0) {
          puVar14 = (ushort *)((int)param_1[4] + 0x10);
          do {
            pfVar11 = (float *)((uint)*puVar14 * 0x10 + (int)param_1[5]);
            fVar2 = (float)(&DAT_0062ac7c)[uVar8] * *pfVar11 +
                    -(float)(&DAT_00628c7c)[uVar8] * pfVar11[2] +
                    -(DAT_00578d2c * -(float)(&DAT_00628c7c)[uVar8] +
                     DAT_00578d24 * (float)(&DAT_0062ac7c)[uVar8]);
            if ((float)_DAT_004c7280 <= fVar2) {
              if ((float)_DAT_004c7280 < fVar2) {
                bVar3 = true;
              }
            }
            else {
              bVar4 = true;
            }
            puVar14 = puVar14 + 1;
            iVar9 = iVar9 + -1;
          } while (iVar9 != 0);
          if ((bVar3) && (bVar4)) {
            DAT_00578d1c._2_2_ = sVar6 + 0x4000;
            DAT_00566a04 = 1;
            DAT_00565d44 = 0;
            _DAT_00578db8 = 0;
            _DAT_005658f0 = *(undefined4 *)((int)fVar1 + 0x120);
            _DAT_005658f4 = *(undefined4 *)((int)fVar1 + 0x124);
            _DAT_005658f8 = *(undefined4 *)((int)fVar1 + 0x128);
            _DAT_0056601c = DAT_00578d24;
            uVar8 = (ushort)(sVar6 + 0x8000U) >> 3;
            _DAT_00566024 = DAT_00578d2c;
            _DAT_00566020 = DAT_00578d28;
            _DAT_005661c8 = 0;
            _DAT_005661c4 = (float)(&DAT_0062ac7c)[uVar8];
            _DAT_005661cc = -(float)(&DAT_00628c7c)[uVar8];
            DAT_00565aac = fVar1;
            if ((float)_DAT_004c7020 <= ABS(_DAT_005661cc)) {
              if (ABS(_DAT_005661c4) < (float)_DAT_004c7020) {
                dVar5 = _DAT_004c77c0;
                if ((float)_DAT_004c7280 < _DAT_005661cc) {
                  dVar5 = _DAT_004c7070;
                }
                _DAT_005661cc = (float)dVar5;
                _DAT_005661c4 = 0.0;
                _DAT_005661c8 = 0;
              }
            }
            else {
              dVar5 = _DAT_004c77c0;
              if ((float)_DAT_004c7280 < _DAT_005661c4) {
                dVar5 = _DAT_004c7070;
              }
              _DAT_005661c4 = (float)dVar5;
              _DAT_005661c8 = 0;
              _DAT_005661cc = 0.0;
            }
          }
        }
      }
    }
  }
LAB_0046a1d7:
  if ((((DAT_00578de0 == 0) && (DAT_00566b40 == 0)) && (fVar1 = param_1[6], fVar1 != 0.0)) &&
     (((*(uint *)((int)fVar1 + 0x34) & 0x2000) != 0 &&
      ((*(uint *)((int)fVar1 + 0x34) & 0x80000000) == 0)))) {
    DAT_00565948 = fVar1;
  }
  return;
}


