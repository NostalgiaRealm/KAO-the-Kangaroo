/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00444010 FUN_00444010
 * Signature and identifiers may be inferred. Body: 00444010-00444141
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float * FUN_00444010(int param_1,uint param_2)

{
  int iVar1;
  float fVar2;
  float *pfVar3;
  float *pfVar4;
  uint local_4;
  
  local_4 = 0;
  if (param_2 != 0) {
    pfVar4 = (float *)(param_1 + 0x10);
    do {
      if (((((DAT_0054dd14 & (uint)pfVar4[-4]) == 0) && (pfVar4[-3] < _DAT_0054dd20)) &&
          (_DAT_0054dd2c < *pfVar4)) &&
         (((pfVar4[-2] < _DAT_0054dd24 && (_DAT_0054dd30 < pfVar4[1])) &&
          ((pfVar4[-1] < _DAT_0054dd28 && (_DAT_0054dd34 < pfVar4[2])))))) {
        (*(code *)pfVar4[4])(pfVar4 + -4,1);
        pfVar3 = (float *)pfVar4[0xf];
        fVar2 = 0.0;
        if (pfVar4[0x12] != 0.0) {
          do {
            if (ABS(_DAT_0054dd3c * *pfVar3 + _DAT_0054dd40 * pfVar3[1] + _DAT_0054dd44 * pfVar3[2]
                    + pfVar3[3]) <= _DAT_0054dd38) {
              iVar1 = thunk_FUN_00443710(pfVar3,pfVar4[10],pfVar3);
              if (iVar1 != 0) {
                return pfVar4 + -4;
              }
            }
            pfVar3 = pfVar3 + 8;
            fVar2 = (float)((int)fVar2 + 1);
          } while ((uint)fVar2 < (uint)pfVar4[0x12]);
        }
      }
      local_4 = local_4 + 1;
      pfVar4 = pfVar4 + 0x80;
    } while (local_4 < param_2);
  }
  return (float *)0x0;
}

