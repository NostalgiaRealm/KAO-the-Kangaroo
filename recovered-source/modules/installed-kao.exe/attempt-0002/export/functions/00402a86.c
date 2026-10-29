/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402a86 thunk_FUN_00485400
 * Signature and identifiers may be inferred. Body: 00402a86-00402a8a
 * Decompiler message: 
 */

void thunk_FUN_00485400(float *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float10 fVar5;
  float10 fVar6;
  float10 fVar7;
  float10 fVar8;
  
  param_1[0x12] = 0.0;
  param_1[0x13] = 0.0;
  fVar4 = param_2[0xd];
  fVar1 = param_2[0xe];
  fVar2 = param_2[0xf];
  fVar5 = (float10)(uint)fVar4 / (float10)(int)param_2[0x10] + (float10)0.5;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  fVar3 = param_2[2];
  param_1[0x11] = 1.180104e-38;
  param_1[2] = fVar3;
  param_1[1] = param_1[1];
  fVar6 = ((float10)(uint)fVar4 + ((float10)(uint)fVar1 * (float10)360.0) / (float10)(uint)fVar2) *
          (float10)0.017444444444444446;
  fVar7 = fVar5 * (float10)128.0;
  fVar8 = (float10)fsin(fVar6);
  fVar6 = (float10)fcos(fVar6);
  *param_1 = (float)(fVar7 * fVar8) + *param_1;
  param_1[2] = (float)(fVar7 * fVar6 + (float10)param_1[2]);
  param_1[0xf] = (float)(fVar5 * (float10)32.0);
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar4 = (float)thunk_FUN_00496250(param_2[0x13],DAT_0058cc64);
    param_1[0x15] = fVar4;
    *(undefined4 *)((int)fVar4 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
  }
  return;
}

