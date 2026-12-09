/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00424a00 FUN_00424a00
 * Signature and identifiers may be inferred. Body: 00424a00-00424b48
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00424a00(int param_1,uint param_2)

{
  float *pfVar1;
  int iVar2;
  float fVar3;
  float *pfVar4;
  float *pfVar5;
  uint local_4;
  
  local_4 = 0;
  if (param_2 != 0) {
    pfVar5 = (float *)(param_1 + 0x10);
    do {
      pfVar1 = pfVar5 + -4;
      if (((((pfVar5 + -4 != DAT_00523d94) && (((uint)*pfVar1 & DAT_00523964) == 0)) &&
           (pfVar5[-3] < _DAT_00523968)) &&
          ((_DAT_00523974 < *pfVar5 && (pfVar5[-2] < _DAT_0052396c)))) &&
         ((_DAT_00523978 < pfVar5[1] &&
          ((pfVar5[-1] < _DAT_00523970 && (_DAT_0052397c < pfVar5[2])))))) {
        (*(code *)pfVar5[4])(pfVar1,1);
        pfVar4 = (float *)pfVar5[0xf];
        fVar3 = 0.0;
        if (pfVar5[0x12] != 0.0) {
          do {
            if (ABS(_DAT_00523984 * *pfVar4 + _DAT_0052398c * pfVar4[2] + _DAT_00523988 * pfVar4[1]
                    + pfVar4[3]) <= _DAT_00523980) {
              iVar2 = FUN_00424bb0(pfVar4,pfVar5[10],pfVar4);
              if (iVar2 != 0) {
                DAT_00523990 = pfVar1;
                return 1;
              }
            }
            pfVar4 = pfVar4 + 8;
            fVar3 = (float)((int)fVar3 + 1);
          } while ((uint)fVar3 < (uint)pfVar5[0x12]);
        }
      }
      local_4 = local_4 + 1;
      pfVar5 = pfVar5 + 0x80;
    } while (local_4 < param_2);
  }
  return 0;
}

