/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402955 thunk_FUN_0048e7d0
 * Signature and identifiers may be inferred. Body: 00402955-00402959
 * Decompiler message: 
 */

void thunk_FUN_0048e7d0(float *param_1,float *param_2)

{
  float fVar1;
  float10 fVar2;
  float10 fVar3;
  undefined8 uStack_18;
  float fStack_10;
  float fStack_c;
  float fStack_4;
  
  param_1[0x13] = 0.0;
  if (param_2[0x12] == 1.4013e-45) {
    uStack_18 = 0.0;
    fStack_10 = -44.0;
    thunk_FUN_00466840(&uStack_18,&uStack_18,DAT_00578d1c._2_2_);
    *param_2 = DAT_00578d24 + (float)uStack_18;
    param_2[1] = DAT_00578d28 + uStack_18._4_4_;
    param_2[2] = DAT_00578d2c + fStack_10;
  }
  fVar2 = (float10)(int)param_1[0x12] * (float10)0.10466666666666667 +
          (float10)param_1[3] * (float10)0.7850000000000001;
  *param_1 = *param_2;
  uStack_18 = (double)fVar2;
  fVar2 = (float10)fsin(fVar2);
  param_1[1] = param_2[1];
  fVar1 = param_2[2];
  param_1[0xf] = 16.0;
  param_1[0x11] = 2.3509886e-38;
  param_1[2] = fVar1;
  fStack_c = (float)(fVar2 * (float10)28.80000114440918);
  fVar2 = (float10)fsin((float10)(int)param_1[0x12] * (float10)0.15700000000000003 +
                        (float10)param_1[3] * (float10)0.7850000000000001);
  fVar3 = (float10)fcos((float10)uStack_18);
  fStack_4 = (float)(fVar3 * (float10)28.80000114440918);
  *param_1 = fStack_c + *param_1;
  param_1[1] = (float)(fVar2 * (float10)12.000000476837158 + (float10)30.0 + (float10)param_1[1]);
  param_1[2] = fStack_4 + param_1[2];
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar1 = (float)thunk_FUN_00496250(param_2[0x13],DAT_0058cc30);
    param_1[0x15] = fVar1;
    *(undefined4 *)((int)fVar1 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
  }
  return;
}

