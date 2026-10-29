/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a2f80 FUN_004a2f80
 * Signature and identifiers may be inferred. Body: 004a2f80-004a30be
 * Decompiler message: 
 */

void FUN_004a2f80(int param_1,int param_2,float *param_3,int param_4,float param_5)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float *pfVar4;
  float *pfVar5;
  
  if (param_4 != 0) {
    pfVar4 = (float *)(param_1 + 8);
    pfVar5 = (float *)(param_2 + 0x10);
    do {
      fVar1 = *param_3 * pfVar4[-2] + *pfVar4 * param_3[8] + param_5 * pfVar4[-1] * param_3[4] +
              param_3[0xc];
      fVar2 = param_3[1] * pfVar4[-2] + param_3[9] * *pfVar4 + pfVar4[-1] * param_3[5] * param_5 +
              param_3[0xd];
      fVar3 = param_3[2] * pfVar4[-2] + param_3[10] * *pfVar4 + param_5 * pfVar4[-1] * param_3[6] +
              param_3[0xe] + 460.0;
      if (32.0 <= fVar3) {
        pfVar5[-1] = (float)DAT_00632c88 * 0.5 +
                     (float)DAT_00632c88 * 0.00125 * (460.0 / fVar3) * fVar1;
        *pfVar5 = (float)DAT_00628c74 * 0.5 -
                  (float)DAT_00628c74 * 0.0016666667 * (460.0 / fVar3) * fVar2;
      }
      pfVar5[-4] = fVar1;
      pfVar5[-3] = fVar2;
      *(float *)((param_2 - param_1) + -0x20 + (int)(pfVar4 + 8)) = fVar3;
      param_4 = param_4 + -1;
      *(undefined1 *)(pfVar5 + 1) = *(undefined1 *)(pfVar4 + 3);
      *(undefined1 *)((int)pfVar5 + 5) = *(undefined1 *)((int)pfVar4 + 0xd);
      *(undefined1 *)((int)pfVar5 + 6) = *(undefined1 *)((int)pfVar4 + 0xe);
      *(undefined1 *)((int)pfVar5 + 7) = *(undefined1 *)((int)pfVar4 + 0xf);
      pfVar4 = pfVar4 + 8;
      pfVar5 = pfVar5 + 8;
    } while (param_4 != 0);
  }
  return;
}

