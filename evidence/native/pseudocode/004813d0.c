// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004813d0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004813d0(float *param_1,float *param_2)

{
  float *pfVar1;
  float fVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  float10 fVar4;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  param_1[0x12] = 0.0;
  local_c = DAT_00578d24 - *param_2;
  local_8 = DAT_00578d28 - param_2[1];
  local_4 = DAT_00578d2c - param_2[2];
  fVar2 = SQRT(local_c * local_c + local_8 * local_8 + local_4 * local_4);
  if ((fVar2 <= (float)_DAT_004c7070) || (0xe < (uint)param_2[0x10])) {
    if (fVar2 == (float)_DAT_004c7280) {
      param_2[0x10] = 0.0;
    }
    param_1[0x11] = 0.0;
  }
  else if (param_2[0xd] == 2.8026e-45) {
    param_1[0x11] = 1.47513e-39;
    param_2[0x10] = (float)((int)param_2[0x10] + 1);
  }
  else {
    param_1[0x11] = 1.180104e-38;
    param_2[0x10] = (float)((int)param_2[0x10] + 1);
  }
  if (_DAT_004c7084 < fVar2) {
    fVar2 = _DAT_004c707c / fVar2;
    local_c = fVar2 * local_c;
    local_8 = local_8 * fVar2;
    local_4 = local_4 * fVar2;
  }
  local_c = local_c * _DAT_004c7a98;
  local_18 = -10.0;
  local_14 = 0.0;
  *param_2 = DAT_00578d24;
  fVar2 = DAT_00578d28;
  local_8 = local_8 * _DAT_004c7a98;
  param_2[1] = DAT_00578d28;
  local_10 = 0.0;
  param_2[2] = DAT_00578d2c;
  local_4 = local_4 * _DAT_004c7a98;
  param_2[1] = param_2[1] + _DAT_004c74f4;
  thunk_FUN_00466840(&local_18,&local_18,CONCAT22((short)((uint)fVar2 >> 0x10),DAT_00578d1c._2_2_));
  fVar4 = (float10)thunk_FUN_004991f0();
  if ((float10)_DAT_004c7a94 <= fVar4 * (float10)_DAT_004c7030) {
    *param_2 = *param_2 - local_18;
    param_2[1] = param_2[1] - local_14;
    fVar2 = param_2[2] - local_10;
  }
  else {
    *param_2 = local_18 + *param_2;
    param_2[1] = local_14 + param_2[1];
    fVar2 = local_10 + param_2[2];
  }
  param_2[2] = fVar2;
  pfVar1 = param_1 + 3;
  *pfVar1 = local_c;
  param_1[4] = local_8;
  param_1[5] = local_4;
  *pfVar1 = *pfVar1 * _DAT_004c736c;
  param_1[4] = param_1[4] * _DAT_004c736c;
  param_1[5] = param_1[5] * _DAT_004c736c;
  fVar4 = (float10)thunk_FUN_004991f0();
  param_1[4] = (float)(fVar4 + (float10)_DAT_004c7248);
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[6] = 0.0;
  param_1[7] = 0.2;
  param_1[8] = 0.0;
  thunk_FUN_004991f0();
  fVar2 = (float)__ftol();
  param_1[0x13] = fVar2;
  fVar4 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)(fVar4 * (float10)_DAT_004c7108 + (float10)_DAT_004c7070);
  if (param_2[0xd] == 2.8026e-45) {
    fVar4 = (float10)thunk_FUN_004991f0();
    param_1[0xf] = (float)(fVar4 * (float10)_DAT_004c7a88 + (float10)_DAT_004c77e8);
    thunk_FUN_004991f0();
    fVar2 = (float)__ftol();
    param_1[0x13] = fVar2;
    local_18 = 0.0;
    local_14 = 0.0;
    local_10 = 8.0;
    thunk_FUN_00466840(&local_18,&local_18,CONCAT22(extraout_var,DAT_00578d1c._2_2_));
    *param_1 = local_18 + *param_1;
    param_1[1] = local_14 + param_1[1];
    param_1[2] = local_10 + param_1[2];
    local_18 = local_18 * _DAT_004c756c;
    local_14 = local_14 * _DAT_004c756c;
    *pfVar1 = local_18;
    local_10 = local_10 * _DAT_004c756c;
    param_1[4] = local_14;
    param_1[5] = local_10;
  }
  *param_2 = DAT_00578d24;
  param_2[1] = DAT_00578d28;
  param_2[2] = DAT_00578d2c;
  if (param_1[0x15] != -NAN) {
    return;
  }
  fVar2 = param_2[0xd];
  if (fVar2 == 0.0) {
    param_1[0x16] = 1.4013e-45;
    uVar3 = DAT_0058cc3c;
  }
  else {
    if (fVar2 != 1.4013e-45) {
      if (fVar2 != 2.8026e-45) {
        return;
      }
      param_1[0x16] = 1.4013e-45;
      fVar2 = (float)thunk_FUN_00496250(param_2[0x13],DAT_004dc86c);
      param_1[0x15] = fVar2;
      *(undefined4 *)((int)fVar2 + 0x34) = 0;
      *(undefined1 *)((int)param_1[0x15] + 0x3e) = 2;
      return;
    }
    param_1[0x16] = 1.4013e-45;
    uVar3 = DAT_004dc868;
  }
  fVar2 = (float)thunk_FUN_00496250(param_2[0x13],uVar3);
  param_1[0x15] = fVar2;
  *(undefined4 *)((int)fVar2 + 0x34) = 0;
  *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
  return;
}


