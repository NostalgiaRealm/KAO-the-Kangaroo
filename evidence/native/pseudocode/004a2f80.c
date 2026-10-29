// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004a2f80

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004a2f80(int param_1,int param_2,float *param_3,int param_4,float param_5)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float *pfVar5;
  float *pfVar6;
  
  if (param_4 != 0) {
    pfVar5 = (float *)(param_1 + 8);
    pfVar6 = (float *)(param_2 + 0x10);
    do {
      fVar2 = *param_3 * pfVar5[-2] + *pfVar5 * param_3[8] + param_5 * pfVar5[-1] * param_3[4] +
              param_3[0xc];
      fVar1 = param_3[1] * pfVar5[-2] + param_3[9] * *pfVar5 + pfVar5[-1] * param_3[5] * param_5 +
              param_3[0xd];
      fVar4 = param_3[2] * pfVar5[-2] + param_3[10] * *pfVar5 + param_5 * pfVar5[-1] * param_3[6] +
              param_3[0xe] + _DAT_004c7ed4;
      if (_DAT_004c7118 <= fVar4) {
        fVar3 = _DAT_004c7ed4 / fVar4;
        pfVar6[-1] = (float)DAT_00632c88 * _DAT_004c714c +
                     (float)DAT_00632c88 * _DAT_004c7ed0 * fVar3 * fVar2;
        *pfVar6 = (float)DAT_00628c74 * _DAT_004c714c -
                  (float)DAT_00628c74 * _DAT_004c7ecc * fVar3 * fVar1;
      }
      pfVar6[-4] = fVar2;
      pfVar6[-3] = fVar1;
      *(float *)((param_2 - param_1) + -0x20 + (int)(pfVar5 + 8)) = fVar4;
      param_4 = param_4 + -1;
      *(undefined1 *)(pfVar6 + 1) = *(undefined1 *)(pfVar5 + 3);
      *(undefined1 *)((int)pfVar6 + 5) = *(undefined1 *)((int)pfVar5 + 0xd);
      *(undefined1 *)((int)pfVar6 + 6) = *(undefined1 *)((int)pfVar5 + 0xe);
      *(undefined1 *)((int)pfVar6 + 7) = *(undefined1 *)((int)pfVar5 + 0xf);
      pfVar5 = pfVar5 + 8;
      pfVar6 = pfVar6 + 8;
    } while (param_4 != 0);
  }
  return;
}


