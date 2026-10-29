/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0048e7d0 FUN_0048e7d0
 * Signature and identifiers may be inferred. Body: 0048e7d0-0048e905
 * Decompiler message: 
 */

void FUN_0048e7d0(float *param_1,float *param_2)

{
  float fVar1;
  float10 fVar2;
  float10 fVar3;
  undefined8 local_18;
  float local_10;
  float local_c;
  float local_4;
  
  param_1[0x13] = 0.0;
  if (param_2[0x12] == 1.4013e-45) {
    local_18 = 0.0;
    local_10 = -44.0;
    thunk_FUN_00466840(&local_18,&local_18,DAT_00578d1c._2_2_);
    *param_2 = DAT_00578d24 + (float)local_18;
    param_2[1] = DAT_00578d28 + local_18._4_4_;
    param_2[2] = DAT_00578d2c + local_10;
  }
  fVar2 = (float10)(int)param_1[0x12] * (float10)0.10466666666666667 +
          (float10)param_1[3] * (float10)0.7850000000000001;
  *param_1 = *param_2;
  local_18 = (double)fVar2;
  fVar2 = (float10)fsin(fVar2);
  param_1[1] = param_2[1];
  fVar1 = param_2[2];
  param_1[0xf] = 16.0;
  param_1[0x11] = 2.3509886e-38;
  param_1[2] = fVar1;
  local_c = (float)(fVar2 * (float10)28.80000114440918);
  fVar2 = (float10)fsin((float10)(int)param_1[0x12] * (float10)0.15700000000000003 +
                        (float10)param_1[3] * (float10)0.7850000000000001);
  fVar3 = (float10)fcos((float10)local_18);
  local_4 = (float)(fVar3 * (float10)28.80000114440918);
  *param_1 = local_c + *param_1;
  param_1[1] = (float)(fVar2 * (float10)12.000000476837158 + (float10)30.0 + (float10)param_1[1]);
  param_1[2] = local_4 + param_1[2];
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar1 = (float)thunk_FUN_00496250(param_2[0x13],DAT_0058cc30);
    param_1[0x15] = fVar1;
    *(undefined4 *)((int)fVar1 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
  }
  return;
}

