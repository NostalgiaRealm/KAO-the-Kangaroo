// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401041

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0040b420(undefined4 *param_1,undefined4 param_2,int param_3)

{
  float *pfVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  int *piVar5;
  uint uVar6;
  uint uVar7;
  float10 fVar8;
  float10 fVar9;
  undefined4 uVar10;
  float fVar11;
  undefined4 uVar12;
  float fVar13;
  int iVar14;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  uint uStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  undefined4 uStack_98;
  float fStack_94;
  float fStack_90;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  undefined4 uStack_50;
  undefined1 auStack_1c [28];
  
  if ((param_3 == 0) && (*(char *)(param_1 + 0x18) != '\b')) {
    param_1[0xd] = param_1[0xd] + 1;
    param_1[0x10] = param_1[0x10] + 1;
  }
  if ((param_1[0x8b] == param_1[0x8a]) && (param_1[0x13] == 0)) {
    param_1[0x10] = param_1[0xd];
    param_1[0x13] = 0;
    param_1[0x1d] = param_1[param_1[0x8a] + 0x31];
  }
  param_1[0x89] = param_3;
  uStack_a8 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
  param_1[0xe] = uStack_a8;
  if ((((((param_1[0x17] == 0) && (DAT_00566998 == 0)) && (param_1[0x49] == 0)) &&
       ((param_1[0x46] != 0 && (*(char *)(param_1 + 0x18) != -1)))) &&
      (*(char *)(param_1 + 0x18) != '\x05')) &&
     (iVar2 = thunk_FUN_00407b50(param_1,0xc1800000), iVar2 != 0)) {
    fStack_80 = DAT_00578d28 + _DAT_004c7114;
    fStack_84 = DAT_00578d24;
    fStack_7c = DAT_00578d2c;
    thunk_FUN_004764e0(8,&fStack_84,0,1);
    param_1[0x17] = 0x32;
    param_1[0x16] = param_1[0x16] + 100;
    DAT_00566998 = 0x104;
    thunk_FUN_00463690(*(short *)(param_1 + 6) << 3,param_1[0x46],0);
    thunk_FUN_00421b70(param_1);
    thunk_FUN_0040b1d0(0,s_Nin_PaIN3__d_004cd6a0,param_1[0x46]);
  }
  if ((param_1[0xa9] == 0) && (*(char *)(param_1 + 0x18) == '\x01')) {
    uVar6 = DAT_004cd5b8 * -0x44bf19b2;
    fStack_b0 = 0.0;
    fStack_b4 = (float)(uVar6 >> 0x10);
    iVar2 = __ftol();
    DAT_004cd5b8 = uVar6 + 7 + iVar2;
    param_1[0xa9] = (uint)(iVar2 == (int)param_1[0x41] / 2);
  }
  if ((((0 < (int)param_1[0x41]) && (*(char *)(param_1 + 0x18) == '\x01')) && (param_1[0xa9] != 0))
     && (((param_1[0x49] == 0 && ((int)((ulonglong)(uint)param_1[0xd] % (ulonglong)uStack_a8) == 0))
         && ((float)param_1[0x1c] + (float)param_1[0x1c] <=
             SQRT(((float)param_1[2] - (float)param_1[0x19]) *
                  ((float)param_1[2] - (float)param_1[0x19]) +
                  ((float)param_1[3] - (float)param_1[0x1a]) *
                  ((float)param_1[3] - (float)param_1[0x1a]) +
                  ((float)param_1[4] - (float)param_1[0x1b]) *
                  ((float)param_1[4] - (float)param_1[0x1b])))))) {
    piVar5 = param_1 + 0x24;
    param_1[0xa9] = 0;
    uVar6 = (uint)(param_1[0x26] != -1) + (uint)(param_1[0x25] != -1) +
            CONCAT31((int3)((ulonglong)(uint)param_1[0xd] % (ulonglong)uStack_a8 >> 8),*piVar5 != -1
                    );
    if (uVar6 != 0) {
      fStack_b0 = 0.0;
      uVar7 = DAT_004cd5b8 * -0x44bf19b2;
      fStack_b4 = (float)(uVar7 >> 0x10);
      uVar3 = __ftol();
      DAT_004cd5b8 = uVar7 + 7 + uVar3;
      uVar3 = uVar3 % uVar6;
      iVar2 = 3;
      do {
        if (*piVar5 != -1) {
          if (uVar3 == 0) {
            param_1[0x11] = iVar2;
            param_1[0x12] = 0;
            param_1[0xb0] = 1;
            break;
          }
          uVar3 = uVar3 - 1;
        }
        iVar2 = iVar2 + 1;
        piVar5 = piVar5 + 1;
      } while (iVar2 < 6);
      *(undefined1 *)(param_1 + 0x18) = 3;
      param_1[0x16] = 5;
    }
  }
  if (((uStack_a8 <= param_1[0xd] + 1) && (*(char *)(param_1 + 0x18) == '\x03')) &&
     (param_1[0x16] == 0)) {
    *(undefined1 *)(param_1 + 0x18) = 1;
    param_1[0x16] = 100;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    param_1[0xb0] = 1;
    uStack_a8 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
  }
  fStack_b4 = (float)param_1[0x19];
  fStack_ac = (float)param_1[0x1b];
  fStack_b0 = DAT_00578d28;
  if ((((*(char *)(param_1 + 0x18) == '\x01') && (param_1[0x16] == 0)) && (param_1[0x49] == 0)) &&
     (0 < DAT_004daad0)) {
    fStack_a4 = fStack_b4 - DAT_00578d24;
    fStack_94 = DAT_00578d28 - DAT_00578d28;
    fStack_b4 = fStack_ac - DAT_00578d2c;
    if ((((SQRT(fStack_a4 * fStack_a4 + fStack_94 * fStack_94 + fStack_b4 * fStack_b4) <=
           (float)param_1[0x1c] * (float)_DAT_004c7300) ||
         ((float)_DAT_004c7070 < (float)param_1[0x55])) &&
        ((DAT_00566998 == 0 && (ABS((float)param_1[0x1a] - DAT_00578d28) < (float)_DAT_004c72f0))))
       && ((((SQRT(fStack_a4 * fStack_a4 + fStack_94 * fStack_94 + fStack_b4 * fStack_b4) <
              (float)param_1[0x1c] ||
             (SQRT(((float)param_1[2] - DAT_00578d24) * ((float)param_1[2] - DAT_00578d24) +
                   ((float)param_1[3] - DAT_00578d28) * ((float)param_1[3] - DAT_00578d28) +
                   ((float)param_1[4] - DAT_00578d2c) * ((float)param_1[4] - DAT_00578d2c)) <=
              (float)param_1[0x54] * (float)_DAT_004c7300)) ||
            (SQRT(((float)param_1[2] - DAT_00578d24) * ((float)param_1[2] - DAT_00578d24) +
                  ((float)param_1[3] - DAT_00578d28) * ((float)param_1[3] - DAT_00578d28) +
                  ((float)param_1[4] - DAT_00578d2c) * ((float)param_1[4] - DAT_00578d2c)) <=
             (float)param_1[0x55])) &&
           (iVar2 = thunk_FUN_00408000(param_1,1,0x3f800000,0x42200000), iVar2 != 0)))) {
      *(undefined1 *)(param_1 + 0x18) = 2;
      param_1[0x11] = 1;
      param_1[0x12] = 0;
      param_1[0xb0] = 1;
      param_1[0xb2] = 0;
    }
  }
  if ((param_1[0x49] == 1) && (param_1[0x16] == 0)) {
    fStack_b4 = (float)param_1[2];
    fStack_90 = fStack_b4 - DAT_00578d24;
    fStack_b0 = (float)param_1[3];
    fStack_ac = (float)param_1[4];
    if (((float)_DAT_004c72f0 <=
         SQRT(fStack_90 * fStack_90 +
              (DAT_00578d28 - DAT_00578d28) * (DAT_00578d28 - DAT_00578d28) +
              (fStack_ac - DAT_00578d2c) * (fStack_ac - DAT_00578d2c))) ||
       ((float)_DAT_004c71b0 <= ABS((float)param_1[3] - DAT_00578d28))) {
      *(undefined1 *)(param_1 + 0x18) = 7;
      param_1[0x16] = 0x32;
      param_1[0x11] = 1;
      param_1[0x12] = 0;
      param_1[0xb0] = 1;
      uVar3 = DAT_004cd5b8 * -0x44bf19b2;
      fStack_b0 = 0.0;
      fStack_b4 = (float)(uVar3 >> 0x10);
      uVar6 = __ftol();
      DAT_004cd5b8 = uVar3 + 7 + uVar6;
      if (uVar6 < 10) {
        *(undefined1 *)(param_1 + 0x18) = 1;
        uVar6 = DAT_004cd5b8 * -0x44bf19b2;
        fStack_b0 = 0.0;
        fStack_b4 = (float)(uVar6 >> 0x10);
        iVar2 = __ftol();
        DAT_004cd5b8 = uVar6 + 7 + iVar2;
        param_1[0x16] = iVar2 + 100;
        param_1[0x11] = 0;
        param_1[0x12] = 0;
        param_1[0xb0] = 1;
      }
    }
    else {
      *(undefined1 *)(param_1 + 0x18) = 1;
      param_1[0x16] = 200;
      param_1[0x11] = 0;
      param_1[0x12] = 0;
      param_1[0xb0] = 1;
    }
  }
  uVar6 = uStack_a8;
  if (((*(char *)(param_1 + 0x18) == '\x04') && (param_1[0x8a] == 6)) && (param_1[0x84] == 1)) {
    param_1[0xb7] = 0x43020000;
  }
  if (((uStack_a8 - 1 <= (uint)param_1[0xd]) && (*(char *)(param_1 + 0x18) == '\x04')) &&
     (param_1[0x8a] == 6)) {
    if (param_1[0x84] == 1) {
      thunk_FUN_0041c010(param_1);
    }
    else {
      *(undefined1 *)(param_1 + 0x18) = 1;
      param_1[0x16] = param_1[0x44];
      param_1[0x11] = 0;
      param_1[0x12] = 0;
      param_1[0xb0] = 1;
    }
  }
  if (((param_1[0x84] == 4) && (DAT_00566998 == 0)) &&
     (iVar2 = thunk_FUN_0041c330(param_1), iVar2 != 0)) {
    thunk_FUN_00463690(*(short *)(param_1 + 6) << 3,param_1[0x46],0);
    thunk_FUN_0040b1d0(0,s_Nin_PaIN4__d_004cd690,param_1[0x46]);
    uStack_50 = 0x10;
    thunk_FUN_004764e0(0x18,&fStack_84,0,0);
    DAT_00566998 = 0x104;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    param_1[0xb0] = 1;
    *(undefined1 *)(param_1 + 0x18) = 1;
    param_1[0x16] = 0x40;
  }
  switch(*(undefined1 *)(param_1 + 0x18)) {
  case 1:
  case 3:
    if ((float)param_1[0x4b] < (float)_DAT_004c7070) {
      param_1[0x4b] = (float)param_1[0x4b] + (float)_DAT_004c72e0;
    }
    thunk_FUN_004099c0(param_1,param_1[0x1d],param_2);
    break;
  case 2:
  case 4:
    thunk_FUN_00409dc0(param_1,param_1[0x1d],param_2);
    break;
  case 5:
  case 6:
    param_1[8] = (float)param_1[8] - (float)_DAT_004c7290;
    thunk_FUN_0043d170(param_1[1],0);
    if ((float)param_1[8] <= (float)_DAT_004c7280) {
      param_1[8] = 0;
      *(undefined1 *)(param_1 + 0x18) = 0xff;
      param_1[0x50] = param_1[0x50] & 0xfffffffe;
      param_1[0x51] = 0;
      uVar4 = __ftol();
      param_1[0x16] = uVar4;
    }
    break;
  case 7:
    if ((float)_DAT_004c72e0 < (float)param_1[0x4b]) {
      param_1[0x4b] = (float)param_1[0x4b] - (float)_DAT_004c72e0;
      thunk_FUN_004099c0(param_1,param_1[0x1d],param_2);
    }
    break;
  case 0x20:
    thunk_FUN_0041c0e0(param_1);
    break;
  case 0x22:
    thunk_FUN_0041cf40(param_1,param_3);
    break;
  case 0x23:
    thunk_FUN_0041d3d0(param_1);
    break;
  case 0x26:
    thunk_FUN_0041f6c0(param_1);
    break;
  case 0x27:
    thunk_FUN_004200c0(param_1);
    break;
  case 0x28:
  case 0x30:
    thunk_FUN_00420200(param_1);
    break;
  case 0x29:
    thunk_FUN_004202d0(param_1);
    break;
  case 0x41:
    thunk_FUN_0041e570(param_1);
    break;
  case 0x42:
    thunk_FUN_0041e960(param_1);
    break;
  case 0x43:
    thunk_FUN_0041e9e0(param_1);
    break;
  case 0x44:
    thunk_FUN_004207e0(param_1);
    break;
  case 0x45:
    thunk_FUN_00420cb0(param_1);
    break;
  case 0x46:
    thunk_FUN_004205e0(param_1);
    break;
  case 0x47:
    thunk_FUN_00420df0(param_1);
    break;
  case 0x48:
    thunk_FUN_00421900(param_1);
    break;
  case 0xff:
    thunk_FUN_0040b1f0(param_1);
  }
  if ((param_3 == 0) && (param_1[0xb0] != 0)) {
    uVar4 = param_1[param_1[0x11] + 0x21];
    param_1[0xb0] = 0;
    param_1[0xc] = uVar4;
    param_1[0x8a] = param_1[0x11];
    param_1[0xd] = param_1[0x12];
  }
  uVar4 = param_1[0xc];
  if ((param_1[0x8b] != param_1[0x8a]) && (param_1[0x13] == 0)) {
    iVar2 = param_1[param_1[0x8a] + 0x29];
    param_1[0x14] = 0;
    param_1[0x13] = iVar2;
    if (iVar2 == 0) {
      param_1[0x1e] = 0;
      param_1[0x1d] = param_1[param_1[0x8a] + 0x31];
    }
    else {
      fStack_b0 = 0.0;
      param_1[0x1e] =
           ((float)param_1[param_1[0x8a] + 0x31] - (float)param_1[param_1[0x8b] + 0x31]) /
           (float)iVar2;
      param_1[0x1d] = param_1[param_1[0x8b] + 0x31];
    }
  }
  if (param_3 == 0) {
    iVar2 = param_1[0x14];
    param_1[0x14] = iVar2 + 1U;
    param_1[0x1d] = (float)param_1[0x1e] + (float)param_1[0x1d];
    if ((uint)param_1[0x13] <= iVar2 + 1U) {
      param_1[0x13] = 0;
      param_1[0x14] = 0;
      param_1[0xf] = param_1[0xc];
      param_1[0x8b] = param_1[0x8a];
    }
  }
  fStack_b4 = (float)param_3 * (float)_DAT_004c7140;
  if (param_1[0x13] == 0) {
    if (*(char *)(param_1 + 0x18) != '\b') {
      _DAT_00513bc4 = 0;
      if (uVar6 <= (uint)param_1[0xd]) {
        param_1[0xd] = (uint)param_1[0xd] % uVar6;
      }
      fStack_a4 = (float)param_1[0xd];
      uStack_a8 = (int)fStack_a4 + 1;
      if (uStack_a8 == uVar6) {
        uStack_a8 = 0;
      }
      iVar14 = 4;
      fVar13 = (float)(int)uStack_a8;
      uVar10 = param_1[1];
      fVar11 = (float)(int)fStack_a4;
      uVar12 = uVar4;
      iVar2 = param_3;
LAB_0040bf2f:
      thunk_FUN_0043be50(uVar10,uVar4,fVar11,uVar12,fVar13,iVar2,iVar14);
    }
  }
  else if (*(char *)(param_1 + 0x18) != '\b') {
    uVar6 = thunk_FUN_0043c500(*param_1,param_1[0xf]);
    fStack_a4 = (float)((uint)param_1[0x10] % uVar6);
    uStack_a8 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
    uStack_a8 = (uint)param_1[0xd] % uStack_a8;
    iVar14 = param_1[0x13] << 2;
    iVar2 = param_3 + param_1[0x14] * 4;
    fVar13 = (float)(int)uStack_a8 + fStack_b4;
    uVar12 = param_1[0xc];
    uVar10 = param_1[1];
    uVar4 = param_1[0xf];
    fVar11 = (float)(int)fStack_a4 + fStack_b4;
    goto LAB_0040bf2f;
  }
  if (param_1[0x16] != 0) {
    param_1[0x16] = param_1[0x16] + -1;
  }
  if (param_1[0x16] != 0) {
    param_1[0x16] = param_1[0x16] + -1;
  }
  if (param_1[0x17] != 0) {
    param_1[0x17] = param_1[0x17] + -1;
  }
  if (param_1[0x17] != 0) {
    param_1[0x17] = param_1[0x17] + -1;
  }
  pfVar1 = (float *)(param_1 + 2);
  fStack_a0 = *pfVar1;
  fStack_9c = (float)param_1[3];
  uStack_98 = param_1[4];
  if ((param_1[0x48] == 0) || (param_3 != 0)) {
LAB_0040bfe0:
    if (param_1[0x49] != 1) goto LAB_0040c059;
  }
  else if (param_1[0x49] != 1) {
    fStack_b4 = *pfVar1;
    fStack_b0 = (float)param_1[3] + _DAT_004c7134;
    fStack_ac = (float)param_1[4];
    iVar2 = thunk_FUN_00444d60(&fStack_b4,auStack_1c,1,0);
    if (iVar2 != 0) {
      param_1[3] = fStack_b0;
    }
    goto LAB_0040bfe0;
  }
  if (param_3 == 0) {
    fStack_a0 = *pfVar1;
    fStack_9c = (float)param_1[3];
    uStack_98 = param_1[4];
    thunk_FUN_00444d60(&fStack_a0,auStack_1c,1,0);
    fVar8 = (float10)fcos((float10)(int)param_1[0x4a] * (float10)_DAT_004c72d0);
    fVar9 = (float10)fsin((float10)(int)param_1[0x4a] * (float10)_DAT_004c72c0);
    fVar8 = (fVar9 * fVar8 * (float10)_DAT_004c72b0 + (float10)_DAT_004c72a0) *
            (float10)(float)param_1[0x4b] + (float10)fStack_9c;
    fStack_9c = (float)fVar8;
    param_1[3] = (float)fVar8;
  }
LAB_0040c059:
  _DAT_00513bec = *(short *)(param_1 + 5) << 3;
  _DAT_00513bee = (*(short *)(param_1 + 6) + 0x1000) * 8;
  _DAT_00513bf0 = *(short *)(param_1 + 7) << 3;
  _DAT_00513c1c = *pfVar1;
  _DAT_00513c20 = param_1[3];
  _DAT_00513c24 = param_1[4];
  _DAT_00513c2c = param_1[8];
  _DAT_00513be8 = 0x24;
  thunk_FUN_0043bdb0(param_1[1],&DAT_00513be8);
  if (param_1[0x84] == 4) {
    thunk_FUN_0041cb10(param_1);
  }
  if (param_1[0x84] == 5) {
    thunk_FUN_0041e400(param_1);
  }
  if (param_1[0x84] == 3) {
    thunk_FUN_0041f1f0(param_1);
  }
  if (param_1[0x84] == 6) {
    thunk_FUN_0041e800(param_1);
  }
  if (param_1[0x84] == 7) {
    thunk_FUN_004212b0(param_1);
  }
  return;
}


