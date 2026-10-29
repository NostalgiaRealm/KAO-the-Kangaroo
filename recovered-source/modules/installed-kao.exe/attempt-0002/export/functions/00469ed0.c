/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00469ed0 FUN_00469ed0
 * Signature and identifiers may be inferred. Body: 00469ed0-0046a318
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00469ed0(float *param_1,float *param_2,int param_3)

{
  float fVar1;
  float fVar2;
  bool bVar3;
  bool bVar4;
  short sVar5;
  short sVar6;
  ushort uVar7;
  int iVar8;
  uint uVar9;
  float *pfVar10;
  uint uVar11;
  uint uVar12;
  ushort *puVar13;
  
  if (param_3 == 2) {
    DAT_00565fc8 = 1;
  }
  if ((param_1[6] == 0.0) || (iVar8 = *(int *)((int)param_1[6] + 0x80), iVar8 == 0)) {
    if ((*(byte *)((int)param_1[4] + 0x19) & 0x10) != 0) {
      iVar8 = 0x14;
      goto LAB_00469f0f;
    }
  }
  else {
LAB_00469f0f:
    iVar8 = thunk_FUN_00463690(0x8000,iVar8,0);
    if ((iVar8 != 0) && (*(int *)((int)param_1[6] + 0xf8) != 0)) {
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
        sVar5 = __ftol();
        sVar6 = sVar5 - DAT_00578d1c._2_2_;
        if ((sVar6 < 0x4000) && (0x2000 < sVar6)) {
          uVar7 = sVar5 + 0xc000;
        }
        else {
          uVar7 = DAT_00578d1c._2_2_;
          if ((-0x4000 < sVar6) && (sVar6 < -0x2000)) {
            uVar7 = sVar5 + 0x4000;
          }
        }
        sVar5 = uVar7 - DAT_00578d1c._2_2_;
        if (sVar5 < 1) {
          if (sVar5 < -0x400) {
            sVar5 = -0x400;
          }
        }
        else if (0x400 < sVar5) {
          DAT_00578d1c._2_2_ = DAT_00578d1c._2_2_ + 0x400;
          goto LAB_0046a1d7;
        }
        DAT_00578d1c._2_2_ = DAT_00578d1c._2_2_ + sVar5;
      }
    }
    else {
      fpatan(-(float10)param_1[2],(float10)*param_1);
      sVar5 = __ftol();
      sVar5 = -sVar5;
      uVar11 = (uint)DAT_00578d1c._2_2_;
      uVar9 = (ushort)(sVar5 + 0x8000U) - 0x4000 & 0xffff;
      if (uVar9 < uVar11) {
        uVar12 = uVar11 - uVar9;
        if (0x8000 < uVar12) {
          uVar12 = (uVar9 - uVar11) + 0x10000;
        }
      }
      else {
        uVar12 = uVar9 - uVar11;
        if (0x8000 < uVar12) {
          uVar12 = (uVar11 - uVar9) + 0x10000;
        }
      }
      if (uVar12 < 0x1000) {
        bVar3 = false;
        bVar4 = false;
        uVar7 = (ushort)(sVar5 + 0xc000U) >> 3;
        iVar8 = ((*(byte *)((int)param_1[4] + 0x18) & 0x40) >> 6) + 3;
        if (iVar8 != 0) {
          puVar13 = (ushort *)((int)param_1[4] + 0x10);
          do {
            pfVar10 = (float *)((uint)*puVar13 * 0x10 + (int)param_1[5]);
            fVar2 = (float)(&DAT_0062ac7c)[uVar7] * *pfVar10 +
                    -(float)(&DAT_00628c7c)[uVar7] * pfVar10[2] +
                    -(DAT_00578d2c * -(float)(&DAT_00628c7c)[uVar7] +
                     DAT_00578d24 * (float)(&DAT_0062ac7c)[uVar7]);
            if (0.0 <= fVar2) {
              if (0.0 < fVar2) {
                bVar3 = true;
              }
            }
            else {
              bVar4 = true;
            }
            puVar13 = puVar13 + 1;
            iVar8 = iVar8 + -1;
          } while (iVar8 != 0);
          if ((bVar3) && (bVar4)) {
            DAT_00578d1c._2_2_ = sVar5 + 0x4000;
            DAT_00566a04 = 1;
            DAT_00565d44 = 0;
            _DAT_00578db8 = 0;
            _DAT_005658f0 = *(undefined4 *)((int)fVar1 + 0x120);
            _DAT_005658f4 = *(undefined4 *)((int)fVar1 + 0x124);
            _DAT_005658f8 = *(undefined4 *)((int)fVar1 + 0x128);
            _DAT_0056601c = DAT_00578d24;
            uVar7 = (ushort)(sVar5 + 0x8000U) >> 3;
            _DAT_00566024 = DAT_00578d2c;
            _DAT_00566020 = DAT_00578d28;
            _DAT_005661c8 = 0;
            _DAT_005661c4 = (float)(&DAT_0062ac7c)[uVar7];
            _DAT_005661cc = -(float)(&DAT_00628c7c)[uVar7];
            DAT_00565aac = fVar1;
            if (0.001 <= ABS(_DAT_005661cc)) {
              if (ABS(_DAT_005661c4) < 0.001) {
                if (_DAT_005661cc <= 0.0) {
                  _DAT_005661cc = -1.0;
                }
                else {
                  _DAT_005661cc = 1.0;
                }
                _DAT_005661c4 = 0.0;
                _DAT_005661c8 = 0;
              }
            }
            else {
              if (_DAT_005661c4 <= 0.0) {
                _DAT_005661c4 = -1.0;
              }
              else {
                _DAT_005661c4 = 1.0;
              }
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

