// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402f36

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00409dc0(int param_1,float param_2,undefined4 param_3)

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
  undefined8 uStack_84;
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  
  fVar3 = param_2;
  if (*(int *)(param_1 + 0x2cc) != 0) {
    *(int *)(param_1 + 0x2cc) = *(int *)(param_1 + 0x2cc) + -1;
  }
  pfVar1 = (float *)(param_1 + 8);
  uStack_84 = (double)CONCAT44(uStack_84._4_4_,
                               (_DAT_00513bd4 - DAT_00578d24) * *(float *)(param_1 + 0x218));
  fStack_7c = (_DAT_00513bdc - DAT_00578d2c) * *(float *)(param_1 + 0x218);
  fStack_74 = *pfVar1 - DAT_00578d24;
  fStack_70 = *(float *)(param_1 + 0xc) - DAT_00578d28;
  fStack_6c = *(float *)(param_1 + 0x10) - DAT_00578d2c;
  fVar10 = (float10)thunk_FUN_0040b190(&fStack_74);
  fStack_74 = ((float)((float10)(float)uStack_84 * -fVar10) + DAT_00578d24) - *pfVar1;
  fVar10 = (float10)fpatan((float10)fStack_74,
                           (-fVar10 * (float10)fStack_7c + (float10)DAT_00578d2c) -
                           (float10)*(float *)(param_1 + 0x10));
  DAT_00513bc8 = (float)(fVar10 * (float10)_DAT_004c70b0);
  if ((float)_DAT_004c7180 < param_2) {
    uStack_84 = (double)(ulonglong)((DAT_00557d3c & 3) * -0x14 + 0x50);
    fStack_78 = (float)thunk_FUN_00408000(param_1,0,0x3f8ccccd,(float)(longlong)uStack_84);
    if ((float)_DAT_004c7258 - ABS(DAT_00513bc8) < (float)_DAT_004c7248) {
      DAT_00513bc8 = 180.0;
    }
    if (*(int *)(param_1 + 0x2cc) != 0) {
      DAT_00513bc8 = 180.0;
    }
    bVar6 = false;
    uVar9 = (uint)fStack_78 & 2;
    if (uVar9 == 0) {
LAB_00409f7c:
      if (((uint)fStack_78 & 4) != 0) goto LAB_00409f81;
    }
    else {
      if (((uint)fStack_78 & 4) == 0) {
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
      uStack_84 = (double)fVar2;
      thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,uStack_84);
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
      uStack_84 = (double)fVar2;
      thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,uStack_84);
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
  fStack_74 = *pfVar1;
  fStack_70 = *(float *)(param_1 + 0xc);
  fStack_6c = *(float *)(param_1 + 0x10);
  uStack_84 = (double)CONCAT44(DAT_00578d28 - DAT_00578d28,fStack_74 - DAT_00578d24);
  fStack_7c = fStack_6c - DAT_00578d2c;
  fVar10 = (float10)thunk_FUN_0040b190(&uStack_84);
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
        uStack_84 = (double)fVar3;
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
    uStack_84 = (double)fVar3;
    if ((float10)fVar3 < (float10)_DAT_004c7210) {
LAB_0040a3eb:
      uStack_84 = (double)fVar3;
      thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,uStack_84);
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
  uStack_84 = (double)CONCAT44(uStack_84._4_4_,fVar3);
  fStack_7c = (float)(fVar10 * (float10)param_2 * (float10)_DAT_004c714c);
  fStack_74 = fVar3 * _DAT_004c71dc + *pfVar1;
  fStack_6c = fStack_7c * _DAT_004c71dc + *(float *)(param_1 + 0x10);
  if (*(int *)(param_1 + 0x230) == 0) {
    *(undefined4 *)(param_1 + 0x2c8) = 0;
  }
  else {
    iVar8 = thunk_FUN_00409840(fStack_74,*(float *)(param_1 + 0xc) + (float)_DAT_004c71d0,fStack_6c,
                               0x42000000,0x41a00000,0x42000000,*(undefined4 *)(param_1 + 0x120));
    if ((iVar8 != 0) || ((float)_DAT_004c71c0 < ABS(DAT_00578d28 - *(float *)(param_1 + 0xc)))) {
      if ((fStack_78 != 9.80909e-45) &&
         (((fStack_78 != 8.40779e-45 && (iVar8 != 2)) && (*(int *)(param_1 + 0x2c8) < 0x3d)))) {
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
          uStack_84 = (double)fVar3;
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
          uStack_84 = (double)fVar3;
          if ((float10)_DAT_004c7210 <= (float10)fVar3) {
            fVar10 = (float10)fVar3 + (float10)_DAT_004c70f8;
            goto LAB_0040a5d3;
          }
        }
        uStack_84 = (double)fVar3;
        thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,uStack_84);
        fVar10 = (float10)FUN_004b314a();
LAB_0040a5d3:
        fVar11 = (float10)_DAT_004c7084;
        *(float *)(param_1 + 0x24) = (float)fVar10;
        if (fVar10 < fVar11) {
          fVar10 = fVar10 + (float10)_DAT_004c7094;
        }
        fStack_78 = (float)fVar10;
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
  *pfVar1 = (float)uStack_84 + *pfVar1;
  *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_1 + 0xc);
  *(float *)(param_1 + 0x10) = fStack_7c + *(float *)(param_1 + 0x10);
  fVar2 = *pfVar1 - *(float *)(param_1 + 100);
  fVar5 = *(float *)(param_1 + 0xc) - *(float *)(param_1 + 0x68);
  fVar4 = *(float *)(param_1 + 0x10) - *(float *)(param_1 + 0x6c);
  fStack_78 = *(float *)(param_1 + 0x70) + *(float *)(param_1 + 0x70);
  fVar3 = *(float *)(param_1 + 0x68);
  uStack_84 = (double)CONCAT44(fVar3,DAT_00578d24);
  fStack_7c = DAT_00578d2c;
  if ((((fStack_78 <= SQRT(fVar2 * fVar2 + fVar5 * fVar5 + fVar4 * fVar4)) &&
       (fVar2 = DAT_00578d24 - *(float *)(param_1 + 100), fVar5 = fVar3 - *(float *)(param_1 + 0x68)
       , fVar4 = DAT_00578d2c - *(float *)(param_1 + 0x6c),
       fStack_78 <= SQRT(fVar2 * fVar2 + fVar5 * fVar5 + fVar4 * fVar4))) &&
      (*(float *)(param_1 + 0x154) < (float)_DAT_004c7070)) ||
     ((*(int *)(param_1 + 0x15c) == 1 &&
      (fVar2 = DAT_00578d24 - *(float *)(param_1 + 100), fVar5 = fVar3 - *(float *)(param_1 + 0x68),
      fVar4 = DAT_00578d2c - *(float *)(param_1 + 0x6c),
      *(float *)(param_1 + 0x70) <= SQRT(fVar2 * fVar2 + fVar5 * fVar5 + fVar4 * fVar4))))) {
    fStack_74 = *pfVar1;
    fVar2 = fStack_74 - DAT_00578d24;
    fStack_70 = *(float *)(param_1 + 0xc);
    fStack_6c = *(float *)(param_1 + 0x10);
    uStack_84 = (double)CONCAT44(fVar3,fVar2);
    if ((*(float *)(param_1 + 0x150) <=
         SQRT(fVar2 * fVar2 +
              (DAT_00578d28 - DAT_00578d28) * (DAT_00578d28 - DAT_00578d28) +
              (fStack_6c - DAT_00578d2c) * (fStack_6c - DAT_00578d2c))) ||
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
    fStack_74 = *pfVar1;
    fVar3 = fStack_74 - DAT_00578d24;
    fStack_70 = *(float *)(param_1 + 0xc);
    fStack_6c = *(float *)(param_1 + 0x10);
    uStack_84 = (double)CONCAT44(uStack_84._4_4_,fVar3);
    if (((((SQRT(fVar3 * fVar3 +
                 (DAT_00578d28 - DAT_00578d28) * (DAT_00578d28 - DAT_00578d28) +
                 (fStack_6c - DAT_00578d2c) * (fStack_6c - DAT_00578d2c)) <
            *(float *)(param_1 + 0x150)) &&
          (ABS(*(float *)(param_1 + 0xc) - DAT_00578d28) < (float)_DAT_004c71b0)) &&
         (DAT_00566998 == 0)) &&
        ((*(int *)(param_1 + 0x58) == 0 && (*(int *)(param_1 + 0x9c) != -1)))) &&
       ((*(char *)(param_1 + 0x60) != '\x04' && (*(int *)(param_1 + 0x118) != 0)))) {
      fVar10 = (float10)fpatan((float10)DAT_00578d24 - (float10)*pfVar1,
                               (float10)DAT_00578d2c - (float10)*(float *)(param_1 + 0x10));
      DAT_00513bc8 = (float)(fVar10 * (float10)_DAT_004c70b0);
      uStack_84 = (double)(ulonglong)*(uint *)(param_1 + 0x18);
      fVar10 = (fVar10 * (float10)_DAT_004c70b0 -
               (float10)(longlong)uStack_84 * (float10)_DAT_004c71ac * (float10)_DAT_004c7098) +
               (float10)_DAT_004c7098;
      fVar3 = (float)fVar10;
      if ((float10)_DAT_004c7084 <= fVar10) {
        if (_DAT_004c7094 <= fVar3) {
          if ((float)_DAT_004c70f8 <= fVar3) {
            uStack_84 = (double)fVar3;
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
        uStack_84 = (double)fVar3;
        if ((float10)fVar3 < (float10)_DAT_004c7210) {
LAB_0040aa11:
          uStack_84 = (double)fVar3;
          thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,uStack_84);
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
    fStack_64 = DAT_00578d28 + _DAT_004c7114;
    fStack_68 = DAT_00578d24;
    fStack_60 = DAT_00578d2c;
    thunk_FUN_004764e0(8,&fStack_68,0,1);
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
    fStack_64 = DAT_00578d28 + _DAT_004c7114;
    fStack_68 = DAT_00578d24;
    fStack_60 = DAT_00578d2c;
    thunk_FUN_004764e0(8,&fStack_68,0,1);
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
    uStack_84 = (double)fVar3;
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
    uStack_84 = (double)fVar3;
    if ((float10)_DAT_004c7210 <= (float10)fVar3) {
      fVar10 = (float10)fVar3 + (float10)_DAT_004c70f8;
      goto LAB_0040ad2f;
    }
  }
  uStack_84 = (double)fVar3;
  thunk_FUN_0040b1d0(0,s_FMOD____f_004cd670,uStack_84);
  fVar10 = (float10)FUN_004b314a();
LAB_0040ad2f:
  fVar11 = (float10)_DAT_004c7084;
  *(float *)(param_1 + 0x24) = (float)fVar10;
  if (fVar10 < fVar11) {
    fVar10 = fVar10 + (float10)_DAT_004c7094;
  }
  fStack_78 = (float)fVar10;
  uVar9 = __ftol();
  *(uint *)(param_1 + 0x18) = uVar9 & 0x1fff;
  return;
}


