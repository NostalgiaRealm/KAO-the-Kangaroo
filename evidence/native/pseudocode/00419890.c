// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00419890

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00419890(float *param_1)

{
  char cVar1;
  int iVar2;
  float fVar3;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  undefined1 local_1c [24];
  int local_4;
  
  if ((*(char *)((int)param_1 + 0x29) != '\0') && (*(char *)((int)param_1 + 0x2a) == '\0')) {
    if ((int)param_1[8] < 2) {
      if (DAT_00557d3c != 0) {
        local_28 = param_1[5];
        local_24 = param_1[6];
        local_20 = param_1[7];
      }
      local_34 = *param_1;
      local_30 = param_1[1];
      local_2c = param_1[2];
      iVar2 = thunk_FUN_00444d60(&local_34,local_1c,1,0);
      if ((iVar2 == 0) || (*(int *)(local_4 + 0x60) == 0)) {
        cVar1 = '\x01';
      }
      else {
        cVar1 = '\0';
      }
      *(char *)((int)param_1 + 0x2b) = cVar1;
      if (cVar1 == '\0') {
        local_30 = local_30 + (float)_DAT_004c7170;
        param_1[5] = local_34;
        param_1[6] = local_30;
        param_1[7] = local_2c;
        if ((((DAT_00557d3c == 0) || ((float)_DAT_004c7180 < ABS(local_28 - local_34))) ||
            ((float)_DAT_004c7180 < ABS(local_24 - local_30))) ||
           ((float)_DAT_004c7180 < ABS(local_20 - local_2c))) {
          param_1[8] = 2.8026e-45;
          param_1[8] = (float)((int)param_1[8] + -1);
          return;
        }
      }
      fVar3 = (float)thunk_FUN_004992c0(8,0x20);
      param_1[8] = fVar3;
    }
    param_1[8] = (float)((int)param_1[8] + -1);
  }
  return;
}


