// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00409dc0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00409dc0(int param_1,float param_2,undefined4 param_3)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  bool bVar6;
  undefined4 uVar7;
  int iVar8;
  uint uVar9;
  float10 fVar10;
  float10 fVar11;
  float10 extraout_ST0;
  undefined8 local_84;
  float local_7c;
  float local_78;
  float local_74;
  float local_70;
  float local_6c;
  float local_68;
  float local_64;
  float local_60;
  
  fVar3 = param_2;
  if (*(int *)(param_1 + 0x2cc) != 0) {
    *(int *)(param_1 + 0x2cc) = *(int *)(param_1 + 0x2cc) + -1;
  }
  pfVar1 = (float *)(param_1 + 8);
  local_84 = (double)CONCAT44(local_84._4_4_,
                              (_DAT_00513bd4 - DAT_00578d24) * *(float *)(param_1 + 0x218));
  local_7c = (_DAT_00513bdc - DAT_00578d2c) * *(float *)(param_1 + 0x218);
  local_74 = *pfVar1 - DAT_00578d24;
  local_70 = *(float *)(param_1 + 0xc) - DAT_00578d28;
  local_6c = *(float *)(param_1 + 0x10) - DAT_00578d2c;
  fVar10 = (float10)thunk_FUN_0040b190(&local_74);
  local_74 = ((float)((float10)(float)local_84 * -fVar10) + DAT_00578d24) - *pfVar1;
  fVar10 = (float10)fpatan((float10)local_74,
                           (-fVar10 * (float10)local_7c + (float10)DAT_00578d2c) -
                           (float10)*(float *)(param_1 + 0x10));
  DAT_00513bc8 = (float)(fVar10 * (float10)_DAT_004c70b0);
  if ((float)_DAT_004c7180 < param_2) {
    local_84 = (double)(ulonglong)((DAT_00557d3c & 3) * -0x14 + 0x50);
    local_78 = (float)thunk_FUN_00408000(param_1,0,0x3f8ccccd,(float)(longlong)local_84);
    if ((float)_DAT_004c7258 - ABS(DAT_00513bc8) < (float)_DAT_004c7248) {
      DAT_00513bc8 = 180.0;
    }
    if (*(int *)(param_1 + 0x2cc) != 0) {
      DAT_00513bc8 = 180.0;
    }
    bVar6 = false;
    uVar9 = (uint)local_78 & 2;
    if (uVar9 == 0) {
LAB_00409f7c:
      if (((uint)local_78 & 4) != 0) goto LAB_00409f81;
    }
    else {
      if (((uint)local_78 & 4) == 0) {
        *(undefined4 *)(param_1 + 0x2cc) = 0x20;
        uVar7 = __ftol();
        *(undefined4 *)(param_1 + 0x2d0) = uVar7;
        bVar6 = true;
        goto LAB_00409f7c;
      }
LAB_00409f81:
      if (uVar9 == 0) {
        *(undefined4 *)(param_1 + 0x2cc) = 0x20;
        uVar7 = __ftol();
        *(undefined4 *)(param_1 + 0x2d0) = uVar7;
        bVar6 = true;
      }
    }
    if (*(int *)(param_1 + 0x2cc) != 0) {
      DAT_00513bc8 = (float)*(int *)(param_1 + 0x2d0) + DAT_00513bc8;
    }
    if (!bVar6) {
      uVar7 = __ftol();
      *(undefined4 *)(param_1 + 0x2cc) = uVar7;
    }
  }
  fVar2 = DAT_00513bc8 + (float)_DAT_004c7098;
  if (_DAT_004c7084 <= fVar2) {
    if (_DAT_004c7094 <= fVar2) {
      if ((float)_DAT_004c70f8 <= fVar2) {
        if ((float10)_DAT_004c7200 <= (float10)fVar2) goto LAB_0040a089;
        fVar10 = (float10)fVar2 - (float10)_DAT_004c70f8;
      }
      else {
        fVar10 = (float10)fVar2 - (float10)_DAT_004c7098;
      }
    }
    else {
      fVar10 = (float10)fVar2;
    }
  }
  else if (fVar2 < (float)_DAT_004c7220) {
    if ((float10)fVar2 < (float10)_DAT_004c7210) {
LAB_0040a089:
      local_84 = (double)fVar2;
      thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,local_84);
      fVar10 = (float10)FUN_004b314a();
    }
    else {
      fVar10 = (float10)fVar2 + (float10)_DAT_004c70f8;
    }
  }
  else {
    fVar10 = (float10)fVar2 + (float10)_DAT_004c7098;
  }
  DAT_00513bc8 = (float)fVar10;
  fVar10 = ABS(fVar10 - (float10)*(float *)(param_1 + 0x24));
  fVar2 = (float)fVar10;
  if ((float10)_DAT_004c7084 <= fVar10) {
    if (_DAT_004c7094 <= fVar2) {
      if ((float)_DAT_004c70f8 <= fVar2) {
        if ((float10)_DAT_004c7200 <= (float10)fVar2) goto LAB_0040a15a;
        fVar10 = (float10)fVar2 - (float10)_DAT_004c70f8;
      }
      else {
        fVar10 = (float10)fVar2 - (float10)_DAT_004c7098;
      }
    }
    else {
      fVar10 = (float10)fVar2;
    }
  }
  else if (fVar2 < (float)_DAT_004c7220) {
    if ((float10)fVar2 < (float10)_DAT_004c7210) {
LAB_0040a15a:
      local_84 = (double)fVar2;
      thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,local_84);
      fVar10 = (float10)FUN_004b314a();
    }
    else {
      fVar10 = (float10)fVar2 + (float10)_DAT_004c70f8;
    }
  }
  else {
    fVar10 = (float10)fVar2 + (float10)_DAT_004c7098;
  }
  _DAT_00513bc4 = (float)(((float10)_DAT_004c7070 - (float10)*(float *)(param_1 + 0x2c)) * fVar10);
  if ((float)_DAT_004c7180 <= param_2) {
    if (param_2 * (float)_DAT_004c7108 < _DAT_00513bc4) {
      param_2 = ((float)_DAT_004c7070 / _DAT_00513bc4) * param_2 * (float)_DAT_004c7108;
      _DAT_00513bc4 = _DAT_00513bc4 * param_2;
    }
  }
  else if ((float)_DAT_004c7070 < _DAT_00513bc4) {
    _DAT_00513bc4 = 1.0;
  }
  if (param_2 < fVar3 * (float)_DAT_004c7108) {
    param_2 = fVar3 * (float)_DAT_004c7108;
  }
  local_74 = *pfVar1;
  local_70 = *(float *)(param_1 + 0xc);
  local_6c = *(float *)(param_1 + 0x10);
  local_84 = (double)CONCAT44(DAT_00578d28 - DAT_00578d28,local_74 - DAT_00578d24);
  local_7c = local_6c - DAT_00578d2c;
  fVar10 = (float10)thunk_FUN_0040b190(&local_84);
  if ((fVar10 < (float10)_DAT_004c71f0) &&
     (ABS(*(float *)(param_1 + 0xc) - DAT_00578d28) < (float)_DAT_004c71e0)) {
    _DAT_00513bc4 = 0.0;
  }
  fVar3 = *(float *)(param_1 + 0x24);
  fVar4 = _DAT_004c707c;
  fVar2 = _DAT_004c7080;
  if ((float)_DAT_004c7098 - ABS(fVar3 - DAT_00513bc8) < ABS(fVar3 - DAT_00513bc8)) {
    fVar4 = _DAT_004c7080;
    fVar2 = _DAT_004c707c;
  }
  if ((fVar3 <= DAT_00513bc8) && (fVar2 = fVar4, DAT_00513bc8 <= fVar3)) {
    fVar2 = _DAT_004c7084;
  }
  _DAT_00513bc4 = fVar2 * _DAT_00513bc4;
  fVar3 = _DAT_00513bc4 + *(float *)(param_1 + 0x24);
  *(float *)(param_1 + 0x24) = fVar3;
  if (_DAT_004c7084 <= fVar3) {
    if (_DAT_004c7094 <= fVar3) {
      if ((float)_DAT_004c70f8 <= fVar3) {
        local_84 = (double)fVar3;
        if ((float10)_DAT_004c7200 <= (float10)fVar3) goto LAB_0040a3eb;
        fVar10 = (float10)fVar3 - (float10)_DAT_004c70f8;
      }
      else {
        fVar10 = (float10)fVar3 - (float10)_DAT_004c7098;
      }
    }
    else {
      fVar10 = (float10)fVar3;
    }
  }
  else if (fVar3 < (float)_DAT_004c7220) {
    local_84 = (double)fVar3;
    if ((float10)fVar3 < (float10)_DAT_004c7210) {
LAB_0040a3eb:
      local_84 = (double)fVar3;
      thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,local_84);
      fVar10 = (float10)FUN_004b314a();
    }
    else {
      fVar10 = (float10)fVar3 + (float10)_DAT_004c70f8;
    }
  }
  else {
    fVar10 = (float10)fVar3 + (float10)_DAT_004c7098;
  }
  DAT_00513bc8 = (float)fVar10;
  fVar11 = (float10)fsin(fVar10 * (float10)_DAT_004c7160);
  fVar10 = (float10)fcos(fVar10 * (float10)_DAT_004c7160);
  fVar3 = (float)(fVar11 * (float10)param_2) * _DAT_004c714c;
  local_84 = (double)CONCAT44(local_84._4_4_,fVar3);
  local_7c = (float)(fVar10 * (float10)param_2 * (float10)_DAT_004c714c);
  local_74 = fVar3 * _DAT_004c71dc + *pfVar1;
  local_6c = local_7c * _DAT_004c71dc + *(float *)(param_1 + 0x10);
  if (*(int *)(param_1 + 0x230) == 0) {
    *(undefined4 *)(param_1 + 0x2c8) = 0;
  }
  else {
    iVar8 = thunk_FUN_00409840(local_74,*(float *)(param_1 + 0xc) + (float)_DAT_004c71d0,local_6c,
                               0x42000000,0x41a00000,0x42000000,*(undefined4 *)(param_1 + 0x120));
    if ((iVar8 != 0) || ((float)_DAT_004c71c0 < ABS(DAT_00578d28 - *(float *)(param_1 + 0xc)))) {
      if ((local_78 != 9.80909e-45) &&
         (((local_78 != 8.40779e-45 && (iVar8 != 2)) && (*(int *)(param_1 + 0x2c8) < 0x3d)))) {
        fVar3 = *(float *)(param_1 + 0x24);
        if (_DAT_004c7084 <= fVar3) {
          if (fVar3 < _DAT_004c7094) {
            fVar10 = (float10)fVar3;
            goto LAB_0040a5d3;
          }
          if (fVar3 < (float)_DAT_004c70f8) {
            fVar10 = (float10)fVar3 - (float10)_DAT_004c7098;
            goto LAB_0040a5d3;
          }
          local_84 = (double)fVar3;
          if ((float10)fVar3 < (float10)_DAT_004c7200) {
            fVar10 = (float10)fVar3 - (float10)_DAT_004c70f8;
            goto LAB_0040a5d3;
          }
        }
        else {
          if ((float)_DAT_004c7220 <= fVar3) {
            fVar10 = (float10)fVar3 + (float10)_DAT_004c7098;
            goto LAB_0040a5d3;
          }
          local_84 = (double)fVar3;
          if ((float10)_DAT_004c7210 <= (float10)fVar3) {
            fVar10 = (float10)fVar3 + (float10)_DAT_004c70f8;
            goto LAB_0040a5d3;
          }
        }
        local_84 = (double)fVar3;
        thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,local_84);
        fVar10 = (float10)FUN_004b314a();
LAB_0040a5d3:
        fVar11 = (float10)_DAT_004c7084;
        *(float *)(param_1 + 0x24) = (float)fVar10;
        if (fVar10 < fVar11) {
          fVar10 = fVar10 + (float10)_DAT_004c7094;
        }
        local_78 = (float)fVar10;
        uVar9 = __ftol();
        *(uint *)(param_1 + 0x18) = uVar9 & 0x1fff;
        *(int *)(param_1 + 0x2c8) = *(int *)(param_1 + 0x2c8) + 1;
        return;
      }
      *(undefined4 *)(param_1 + 0x44) = 0;
      *(undefined4 *)(param_1 + 0x48) = 0;
      *(undefined4 *)(param_1 + 0x2c0) = 1;
      *(undefined1 *)(param_1 + 0x60) = 1;
      *(undefined4 *)(param_1 + 0x58) = 400;
      thunk_FUN_004a3b30(pfVar1,param_3);
    }
  }
  *pfVar1 = (float)local_84 + *pfVar1;
  *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_1 + 0xc);
  *(float *)(param_1 + 0x10) = local_7c + *(float *)(param_1 + 0x10);
  fVar2 = *pfVar1 - *(float *)(param_1 + 100);
  fVar5 = *(float *)(param_1 + 0xc) - *(float *)(param_1 + 0x68);
  fVar4 = *(float *)(param_1 + 0x10) - *(float *)(param_1 + 0x6c);
  local_78 = *(float *)(param_1 + 0x70) + *(float *)(param_1 + 0x70);
  fVar3 = *(float *)(param_1 + 0x68);
  local_84 = (double)CONCAT44(fVar3,DAT_00578d24);
  local_7c = DAT_00578d2c;
  if ((((local_78 <= SQRT(fVar2 * fVar2 + fVar5 * fVar5 + fVar4 * fVar4)) &&
       (fVar2 = DAT_00578d24 - *(float *)(param_1 + 100), fVar5 = fVar3 - *(float *)(param_1 + 0x68)
       , fVar4 = DAT_00578d2c - *(float *)(param_1 + 0x6c),
       local_78 <= SQRT(fVar2 * fVar2 + fVar5 * fVar5 + fVar4 * fVar4))) &&
      (*(float *)(param_1 + 0x154) < (float)_DAT_004c7070)) ||
     ((*(int *)(param_1 + 0x15c) == 1 &&
      (fVar2 = DAT_00578d24 - *(float *)(param_1 + 100), fVar5 = fVar3 - *(float *)(param_1 + 0x68),
      fVar4 = DAT_00578d2c - *(float *)(param_1 + 0x6c),
      *(float *)(param_1 + 0x70) <= SQRT(fVar2 * fVar2 + fVar5 * fVar5 + fVar4 * fVar4))))) {
    local_74 = *pfVar1;
    fVar2 = local_74 - DAT_00578d24;
    local_70 = *(float *)(param_1 + 0xc);
    local_6c = *(float *)(param_1 + 0x10);
    local_84 = (double)CONCAT44(fVar3,fVar2);
    if ((*(float *)(param_1 + 0x150) <=
         SQRT(fVar2 * fVar2 +
              (DAT_00578d28 - DAT_00578d28) * (DAT_00578d28 - DAT_00578d28) +
              (local_6c - DAT_00578d2c) * (local_6c - DAT_00578d2c))) ||
       (((float)_DAT_004c71b0 <= ABS(*(float *)(param_1 + 0xc) - DAT_00578d28) ||
        (*(int *)(param_1 + 0x9c) == -1)))) {
      if (*(int *)(param_1 + 0x8c) == -1) {
        *(undefined4 *)(param_1 + 0x44) = 0;
        *(undefined4 *)(param_1 + 0x48) = 0;
        *(undefined4 *)(param_1 + 0x2c0) = 1;
        *(undefined1 *)(param_1 + 0x60) = 1;
        if (*(int *)(param_1 + 0x15c) == 0) {
          *(undefined4 *)(param_1 + 0x58) = 600;
        }
        else {
          *(undefined4 *)(param_1 + 0x58) = 100;
        }
      }
      else {
        *(undefined4 *)(param_1 + 0x44) = 2;
        *(undefined4 *)(param_1 + 0x48) = 0;
        *(undefined4 *)(param_1 + 0x2c0) = 1;
        *(undefined1 *)(param_1 + 0x60) = 3;
        *(undefined4 *)(param_1 + 0x58) = 0;
      }
      thunk_FUN_004a3b30(pfVar1,param_3);
    }
  }
  if (0 < DAT_004daad0) {
    local_74 = *pfVar1;
    fVar3 = local_74 - DAT_00578d24;
    local_70 = *(float *)(param_1 + 0xc);
    local_6c = *(float *)(param_1 + 0x10);
    local_84 = (double)CONCAT44(local_84._4_4_,fVar3);
    if (((((SQRT(fVar3 * fVar3 +
                 (DAT_00578d28 - DAT_00578d28) * (DAT_00578d28 - DAT_00578d28) +
                 (local_6c - DAT_00578d2c) * (local_6c - DAT_00578d2c)) <
            *(float *)(param_1 + 0x150)) &&
          (ABS(*(float *)(param_1 + 0xc) - DAT_00578d28) < (float)_DAT_004c71b0)) &&
         (DAT_00566998 == 0)) &&
        ((*(int *)(param_1 + 0x58) == 0 && (*(int *)(param_1 + 0x9c) != -1)))) &&
       ((*(char *)(param_1 + 0x60) != '\x04' && (*(int *)(param_1 + 0x118) != 0)))) {
      fVar10 = (float10)fpatan((float10)DAT_00578d24 - (float10)*pfVar1,
                               (float10)DAT_00578d2c - (float10)*(float *)(param_1 + 0x10));
      DAT_00513bc8 = (float)(fVar10 * (float10)_DAT_004c70b0);
      local_84 = (double)(ulonglong)*(uint *)(param_1 + 0x18);
      fVar10 = (fVar10 * (float10)_DAT_004c70b0 -
               (float10)(longlong)local_84 * (float10)_DAT_004c71ac * (float10)_DAT_004c7098) +
               (float10)_DAT_004c7098;
      fVar3 = (float)fVar10;
      if ((float10)_DAT_004c7084 <= fVar10) {
        if (_DAT_004c7094 <= fVar3) {
          if ((float)_DAT_004c70f8 <= fVar3) {
            local_84 = (double)fVar3;
            if ((float10)_DAT_004c7200 <= (float10)fVar3) goto LAB_0040aa11;
            fVar10 = (float10)fVar3 - (float10)_DAT_004c70f8;
          }
          else {
            fVar10 = (float10)fVar3 - (float10)_DAT_004c7098;
          }
        }
        else {
          fVar10 = (float10)fVar3;
        }
      }
      else if (fVar3 < (float)_DAT_004c7220) {
        local_84 = (double)fVar3;
        if ((float10)fVar3 < (float10)_DAT_004c7210) {
LAB_0040aa11:
          local_84 = (double)fVar3;
          thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,local_84);
          fVar10 = (float10)FUN_004b314a();
        }
        else {
          fVar10 = (float10)fVar3 + (float10)_DAT_004c70f8;
        }
      }
      else {
        fVar10 = (float10)fVar3 + (float10)_DAT_004c7098;
      }
      DAT_00513bc8 = (float)fVar10;
      _DAT_00513be0 = __ftol();
      if ((((float10)_DAT_004c71a0 < extraout_ST0) || (extraout_ST0 < (float10)_DAT_004c7190)) &&
         (*(int *)(param_1 + 0x58) == 0)) {
        *(undefined4 *)(param_1 + 0x44) = 6;
        *(undefined4 *)(param_1 + 0x48) = 0;
        *(undefined4 *)(param_1 + 0x2c0) = 1;
        *(undefined1 *)(param_1 + 0x60) = 4;
      }
    }
  }
  iVar8 = thunk_FUN_00407b50(param_1,0xc1800000);
  if ((((iVar8 != 0) && (DAT_00566998 == 0)) && (*(int *)(param_1 + 0x58) == 0)) &&
     (*(int *)(param_1 + 0x118) != 0)) {
    if (*(char *)(param_1 + 0x60) != '\x04') {
      *(undefined4 *)(param_1 + 0x44) = 0;
      *(undefined4 *)(param_1 + 0x48) = 0;
      *(undefined4 *)(param_1 + 0x2c0) = 1;
      *(undefined1 *)(param_1 + 0x60) = 1;
      *(undefined4 *)(param_1 + 0x58) = *(undefined4 *)(param_1 + 0x10c);
    }
    *(undefined4 *)(param_1 + 0x5c) = 0x32;
    DAT_00566998 = 0x104;
    thunk_FUN_00463690(*(short *)(param_1 + 0x18) << 3,*(undefined4 *)(param_1 + 0x118),0);
    thunk_FUN_00421b70(param_1);
    thunk_FUN_0040b1d0(0,s_Nin_PaIN1__d_004cd660,*(undefined4 *)(param_1 + 0x118));
    local_64 = DAT_00578d28 + _DAT_004c7114;
    local_68 = DAT_00578d24;
    local_60 = DAT_00578d2c;
    thunk_FUN_004764e0(8,&local_68,0,1);
    if (*(int *)(param_1 + 0x210) == 6) {
      thunk_FUN_0041e9a0(param_1);
    }
    thunk_FUN_004a3b30(pfVar1,param_3);
  }
  if (((*(char *)(param_1 + 0x60) == '\x04') && (DAT_00566998 == 0)) &&
     ((*(int *)(param_1 + 0x118) != 0 &&
      (iVar8 = thunk_FUN_00407b50(param_1,0xc1800000), iVar8 != 0)))) {
    *(undefined4 *)(param_1 + 0x5c) = 0x32;
    DAT_00566998 = 0x104;
    thunk_FUN_00463690(*(short *)(param_1 + 0x18) << 3,*(undefined4 *)(param_1 + 0x118),0);
    thunk_FUN_00421b70(param_1);
    thunk_FUN_0040b1d0(0,s_Nin_PaIN2__d_004cd650,*(undefined4 *)(param_1 + 0x118));
    local_64 = DAT_00578d28 + _DAT_004c7114;
    local_68 = DAT_00578d24;
    local_60 = DAT_00578d2c;
    thunk_FUN_004764e0(8,&local_68,0,1);
    *(undefined4 *)(param_1 + 0x44) = 0;
    *(undefined4 *)(param_1 + 0x48) = 0;
    *(undefined4 *)(param_1 + 0x2c0) = 1;
    *(undefined1 *)(param_1 + 0x60) = 1;
    *(undefined4 *)(param_1 + 0x58) = *(undefined4 *)(param_1 + 0x110);
    thunk_FUN_004a3b30(pfVar1,param_3);
  }
  fVar3 = *(float *)(param_1 + 0x24);
  if (_DAT_004c7084 <= fVar3) {
    if (fVar3 < _DAT_004c7094) {
      fVar10 = (float10)fVar3;
      goto LAB_0040ad2f;
    }
    if (fVar3 < (float)_DAT_004c70f8) {
      fVar10 = (float10)fVar3 - (float10)_DAT_004c7098;
      goto LAB_0040ad2f;
    }
    local_84 = (double)fVar3;
    if ((float10)fVar3 < (float10)_DAT_004c7200) {
      fVar10 = (float10)fVar3 - (float10)_DAT_004c70f8;
      goto LAB_0040ad2f;
    }
  }
  else {
    if ((float)_DAT_004c7220 <= fVar3) {
      fVar10 = (float10)fVar3 + (float10)_DAT_004c7098;
      goto LAB_0040ad2f;
    }
    local_84 = (double)fVar3;
    if ((float10)_DAT_004c7210 <= (float10)fVar3) {
      fVar10 = (float10)fVar3 + (float10)_DAT_004c70f8;
      goto LAB_0040ad2f;
    }
  }
  local_84 = (double)fVar3;
  thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,local_84);
  fVar10 = (float10)FUN_004b314a();
LAB_0040ad2f:
  fVar11 = (float10)_DAT_004c7084;
  *(float *)(param_1 + 0x24) = (float)fVar10;
  if (fVar10 < fVar11) {
    fVar10 = fVar10 + (float10)_DAT_004c7094;
  }
  local_78 = (float)fVar10;
  uVar9 = __ftol();
  *(uint *)(param_1 + 0x18) = uVar9 & 0x1fff;
  return;
}


