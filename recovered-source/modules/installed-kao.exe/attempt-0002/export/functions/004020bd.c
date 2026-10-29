/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004020bd thunk_FUN_0046a490
 * Signature and identifiers may be inferred. Body: 004020bd-004020c1
 * Decompiler message: 
 */

void thunk_FUN_0046a490(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float *pfVar5;
  int iVar6;
  float fStack_c;
  
  if (0 < DAT_00513c30) {
    pfVar5 = (float *)&DAT_00513c50;
    iVar6 = DAT_00513c30;
    do {
      if (((((uint)pfVar5[0x4c] & 1) != 0) && (fVar1 = pfVar5[0xb3], pfVar5[-1] <= DAT_00578d28)) &&
         (DAT_00578d28 <= pfVar5[0xb2] + pfVar5[-1])) {
        fStack_c = DAT_00578d24 - pfVar5[-2];
        fVar2 = DAT_00578d2c - *pfVar5;
        fVar4 = SQRT(fStack_c * fStack_c + fVar2 * fVar2);
        if (fVar4 <= fVar1) {
          fVar3 = SQRT(fStack_c * fStack_c + fVar2 * fVar2);
          if (fVar3 <= 0.0) {
            fVar2 = 0.0;
            fStack_c = 1.0;
          }
          else {
            fVar3 = 1.0 / fVar3;
            fStack_c = fStack_c * fVar3;
            fVar2 = fVar2 * fVar3;
          }
          fVar3 = 10.0;
          if (fVar1 < fVar4 + 10.0) {
            fVar3 = fVar1 - fVar4;
          }
          DAT_00578d24 = DAT_00578d24 + fStack_c * fVar3;
          DAT_00578d28 = DAT_00578d28 + fVar3 * 0.0;
          DAT_00578d2c = DAT_00578d2c + fVar2 * fVar3;
        }
      }
      pfVar5 = pfVar5 + 0xb8;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  return;
}

