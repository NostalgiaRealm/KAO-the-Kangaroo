/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00485ee0 FUN_00485ee0
 * Signature and identifiers may be inferred. Body: 00485ee0-00486043
 * Decompiler message: 
 */

void FUN_00485ee0(undefined4 *param_1,int param_2)

{
  float fVar1;
  undefined4 uVar2;
  int iVar3;
  float10 fVar4;
  
  param_1[0x12] = 0;
  *param_1 = *(undefined4 *)(param_2 + 0xc);
  param_1[1] = *(undefined4 *)(param_2 + 0x10);
  param_1[2] = *(undefined4 *)(param_2 + 0x14);
  param_1[3] = *(float *)(param_2 + 0x18) - *(float *)(param_2 + 0xc);
  param_1[4] = *(float *)(param_2 + 0x1c) - *(float *)(param_2 + 0x10);
  param_1[5] = *(float *)(param_2 + 0x20) - *(float *)(param_2 + 0x14);
  param_1[0xd] = param_1[4];
  fVar1 = SQRT((float)param_1[5] * (float)param_1[5] +
               (float)param_1[4] * (float)param_1[4] + (float)param_1[3] * (float)param_1[3]);
  if (0.0 < fVar1) {
    fVar1 = 1.0 / fVar1;
    param_1[3] = fVar1 * (float)param_1[3];
    param_1[4] = fVar1 * (float)param_1[4];
    param_1[5] = fVar1 * (float)param_1[5];
  }
  fVar4 = (float10)*(uint *)(param_2 + 0x34) + (float10)16.0;
  param_1[3] = (float)(fVar4 * (float10)(float)param_1[3]);
  param_1[4] = (float)(fVar4 * (float10)(float)param_1[4]);
  param_1[5] = (float)(fVar4 * (float10)(float)param_1[5]);
  uVar2 = __ftol();
  param_1[0x13] = uVar2;
  param_1[4] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[0xf] = 0x42400000;
  param_1[0x11] = *(undefined4 *)(param_2 + 0x44);
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar3 = thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_0058cc70);
    param_1[0x15] = iVar3;
    *(undefined4 *)(iVar3 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 0;
  }
  *(undefined4 *)(param_2 + 0x3c) = 1;
  return;
}

