/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401a78 thunk_FUN_0047f660
 * Signature and identifiers may be inferred. Body: 00401a78-00401a7c
 * Decompiler message: 
 */

void thunk_FUN_0047f660(float *param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float10 fVar3;
  
  param_1[0x12] = 0.0;
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)(fVar3 * (float10)0.5 + (float10)0.5);
  fVar2 = *(float *)(param_2 + 0x18);
  fVar1 = *(float *)(param_2 + 0xc);
  fVar3 = (float10)thunk_FUN_004991f0();
  *param_1 = (float)(fVar3 * (float10)(fVar2 - fVar1) + (float10)*(float *)(param_2 + 0xc));
  param_1[1] = *(float *)(param_2 + 0x10);
  fVar2 = *(float *)(param_2 + 0x20);
  fVar1 = *(float *)(param_2 + 0x14);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[2] = (float)(fVar3 * (float10)(fVar2 - fVar1) + (float10)*(float *)(param_2 + 0x14));
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[3] = (float)((float10)1.0 - (fVar3 + fVar3));
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[4] = (float)(((float10)1.3 - (float10)param_1[0xf]) * fVar3 * (float10)3.0 + (float10)3.0)
  ;
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[6] = 0.0;
  param_1[5] = (float)((float10)1.0 - (fVar3 + fVar3));
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[8] = 0.0;
  param_1[7] = (float)((float10)-0.03 - fVar3 * (float10)0.05999999865889549);
  param_1[0x11] = *(float *)(param_2 + 0x44);
  thunk_FUN_004991f0();
  fVar2 = (float)__ftol();
  param_1[0x13] = fVar2;
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar2 = (float)thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_0058cc2c);
    param_1[0x15] = fVar2;
    *(undefined4 *)((int)fVar2 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
  }
  return;
}

