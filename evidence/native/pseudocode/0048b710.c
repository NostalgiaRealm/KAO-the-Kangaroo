// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048b710

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048b710(float *param_1,float *param_2)

{
  undefined4 *puVar1;
  float fVar2;
  
  param_1[0x12] = 0.0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[9] = *param_1;
  param_1[10] = param_1[1];
  param_1[0xb] = param_1[2];
  param_1[6] = 0.0;
  param_1[7] = 0.0;
  param_1[8] = 0.0;
  param_1[3] = *param_2 - param_2[9];
  param_1[4] = param_2[1] - param_2[10];
  param_1[5] = param_2[2] - param_2[0xb];
  param_1[3] = param_1[3] * _DAT_004c756c;
  param_1[4] = param_1[4] * _DAT_004c756c;
  param_1[5] = param_1[5] * _DAT_004c756c;
  param_1[0xf] = 15.0;
  param_1[0x11] = -1.7146522e+38;
  param_1[0x13] = 8.40779e-44;
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar2 = (float)thunk_FUN_00496250(param_2[0x13],DAT_0058cc90);
    param_1[0x15] = fVar2;
    *(undefined4 *)((int)fVar2 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
    puVar1 = (undefined4 *)param_1[0x15];
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
  }
  return;
}


