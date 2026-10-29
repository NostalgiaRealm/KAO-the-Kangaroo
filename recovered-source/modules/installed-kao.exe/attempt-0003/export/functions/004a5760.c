/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a5760 reviewed_ilt_target_004a5760
 * Signature and identifiers may be inferred. Body: 004a5760-004a57de
 * Decompiler message: 
 */

float10 reviewed_ilt_target_004a5760(float *param_1)

{
  float fVar1;
  float *pfVar2;
  float *pfVar3;
  int iVar4;
  int iVar5;
  float *pfVar6;
  float *pfVar7;
  float fStack_4;
  
  pfVar2 = param_1;
  fStack_4 = 0.0;
  param_1 = (float *)0x2;
  pfVar6 = pfVar2;
  do {
    pfVar7 = pfVar2 + 1;
    iVar5 = 2;
    do {
      pfVar3 = pfVar2 + 2;
      iVar4 = 2;
      do {
        fVar1 = SQRT(*pfVar3 * *pfVar3 + *pfVar6 * *pfVar6 + *pfVar7 * *pfVar7);
        if (fStack_4 < fVar1) {
          fStack_4 = fVar1;
        }
        pfVar3 = pfVar3 + 3;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
      pfVar7 = pfVar7 + 3;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
    pfVar6 = pfVar6 + 3;
    param_1 = (float *)((int)param_1 + -1);
  } while (param_1 != (float *)0x0);
  return (float10)fStack_4;
}

