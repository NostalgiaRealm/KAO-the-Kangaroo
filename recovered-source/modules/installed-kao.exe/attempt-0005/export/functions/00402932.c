/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402932 thunk_FUN_00494f00
 * Signature and identifiers may be inferred. Body: 00402932-00402936
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00494f00(float *param_1,float *param_2,float *param_3,int param_4)

{
  float fVar1;
  byte bVar2;
  
  if (-1 < param_4 + -1) {
    do {
      param_1[2] = param_2[1] * param_3[6] + param_2[2] * param_3[10] + *param_2 * param_3[2] +
                   param_3[0xe];
      *param_1 = param_2[1] * param_3[4] + param_2[2] * param_3[8] + *param_2 * *param_3 +
                 param_3[0xc];
      param_1[1] = param_2[1] * param_3[5] + param_2[2] * param_3[9] + *param_2 * param_3[1] +
                   param_3[0xd];
      fVar1 = param_1[2];
      if (param_1[2] < _DAT_004de82c) {
        bVar2 = 0x10;
        if (fVar1 < -(_DAT_005b45c0 * *param_1)) {
          bVar2 = 0x11;
        }
        if (fVar1 < _DAT_005b45c0 * *param_1) {
          bVar2 = bVar2 | 2;
        }
        if (fVar1 < _DAT_005b45c4 * param_1[1]) {
          bVar2 = bVar2 | 4;
        }
        if (fVar1 < -(_DAT_005b45c4 * param_1[1])) {
          bVar2 = bVar2 | 8;
        }
      }
      else {
        fVar1 = 1.0 / fVar1;
        bVar2 = 0;
        param_1[3] = fVar1;
        param_1[4] = _DAT_005b45a0 * *param_1 * fVar1 + _DAT_005b45a8;
        param_1[5] = _DAT_005b45ac - _DAT_005b45a4 * param_1[1] * fVar1;
        if (DAT_004de7e8 < param_1[2]) {
          bVar2 = 0x20;
        }
        if (_DAT_005b45b0 <= param_1[4]) {
          if (_DAT_005b45b8 < param_1[4]) {
            bVar2 = bVar2 | 2;
          }
        }
        else {
          bVar2 = bVar2 | 1;
        }
        if (_DAT_005b45b4 <= param_1[5]) {
          if (_DAT_005b45bc < param_1[5]) {
            bVar2 = bVar2 | 8;
          }
        }
        else {
          bVar2 = bVar2 | 4;
        }
      }
      param_2 = param_2 + 4;
      param_1[6] = (float)(uint)bVar2;
      param_1 = param_1 + 8;
      param_4 = param_4 + -1;
    } while (param_4 != 0);
  }
  return;
}

