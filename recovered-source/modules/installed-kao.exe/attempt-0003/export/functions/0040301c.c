/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040301c thunk_FUN_0047b6b0
 * Signature and identifiers may be inferred. Body: 0040301c-00403020
 * Decompiler message: 
 */

void thunk_FUN_0047b6b0(float *param_1,int param_2)

{
  float fVar1;
  undefined4 *puVar2;
  float fVar3;
  float10 fVar4;
  
  if (*(int *)(param_2 + 0x48) == 1) {
    fVar4 = (float10)thunk_FUN_004991f0();
    *param_1 = (float)(((float10)*(float *)(param_2 + 0x18) - (float10)*(float *)(param_2 + 0xc)) *
                       fVar4 + (float10)*(float *)(param_2 + 0xc));
    param_1[1] = (float)(((float10)*(float *)(param_2 + 0x1c) - (float10)*(float *)(param_2 + 0x10))
                         * fVar4 + (float10)*(float *)(param_2 + 0x10));
    param_1[2] = (float)(((float10)*(float *)(param_2 + 0x20) - (float10)*(float *)(param_2 + 0x14))
                         * fVar4 + (float10)*(float *)(param_2 + 0x14));
    param_1[1] = *(float *)(param_2 + 0x10);
  }
  else {
    fVar3 = *(float *)(param_2 + 0x18);
    fVar1 = *(float *)(param_2 + 0xc);
    fVar4 = (float10)thunk_FUN_004991f0();
    *param_1 = (float)(fVar4 * (float10)(fVar3 - fVar1) + (float10)*(float *)(param_2 + 0xc));
    param_1[1] = *(float *)(param_2 + 0x10);
    fVar3 = *(float *)(param_2 + 0x20);
    fVar1 = *(float *)(param_2 + 0x14);
    fVar4 = (float10)thunk_FUN_004991f0();
    param_1[2] = (float)(fVar4 * (float10)(fVar3 - fVar1) + (float10)*(float *)(param_2 + 0x14));
  }
  fVar4 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)((fVar4 + (float10)0.5) * (float10)0.7);
  thunk_FUN_004991f0();
  fVar3 = (float)__ftol();
  param_1[0x12] = fVar3;
  param_1[0xd] = *(float *)(param_2 + 0x1c);
  param_1[3] = 0.0;
  param_1[5] = 0.0;
  param_1[6] = 0.0;
  param_1[7] = 4e-06;
  param_1[8] = 0.0;
  param_1[4] = (param_1[0xf] * 0.14285715 + 0.1) * 4.0;
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar3 = (float)thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_0058cc08);
    param_1[0x15] = fVar3;
    *(undefined4 *)((int)fVar3 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
    puVar2 = (undefined4 *)param_1[0x15];
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    *(undefined4 *)((int)param_1[0x15] + 0x34) = 0xc8787878;
  }
  return;
}

