/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004020d6 thunk_FUN_0043a030
 * Signature and identifiers may be inferred. Body: 004020d6-004020da
 * Decompiler message: 
 */

int thunk_FUN_0043a030(float *param_1,float *param_2,int param_3,float *param_4,int param_5)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  bool bVar9;
  undefined1 uVar10;
  int iVar11;
  int iVar12;
  float *pfVar13;
  float *pfVar14;
  float *pfVar15;
  float *pfVar16;
  float10 fVar17;
  float10 fVar18;
  float10 fVar19;
  int iStack_1c;
  int iStack_14;
  
  iVar11 = 0;
  iStack_1c = 0;
  fVar17 = (float10)*param_2 * (float10)*param_4 + (float10)param_2[1] * (float10)param_4[1] +
           (float10)param_4[2];
  if (param_3 < 1) {
    iStack_1c = 0;
  }
  else {
    pfVar13 = param_2 + 4;
    iStack_14 = param_3;
    bVar9 = (float10)0.0 <= fVar17;
    do {
      iVar11 = iVar11 + 1;
      pfVar14 = param_2;
      if (iVar11 != param_3) {
        pfVar14 = pfVar13 + 4;
      }
      if (bVar9 != false) {
        pfVar15 = pfVar13 + -4;
        pfVar16 = param_1;
        for (iVar12 = 8; iVar12 != 0; iVar12 = iVar12 + -1) {
          *pfVar16 = *pfVar15;
          pfVar15 = pfVar15 + 1;
          pfVar16 = pfVar16 + 1;
        }
        iStack_1c = iStack_1c + 1;
        param_1 = param_1 + 8;
      }
      fVar18 = (float10)*pfVar14 * (float10)*param_4 + (float10)pfVar14[1] * (float10)param_4[1] +
               (float10)param_4[2];
      if (bVar9 != (float10)0.0 <= fVar18) {
        if ((float10)0.0 < fVar17) {
          thunk_FUN_00439e10(param_1,pfVar14,pfVar13 + -4,(float)(fVar18 / (fVar18 - fVar17)),
                             param_5);
        }
        else {
          fVar17 = fVar17 / (fVar17 - fVar18);
          fVar1 = pfVar13[-1];
          fVar2 = *pfVar13;
          fVar3 = pfVar13[1];
          fVar4 = pfVar13[-1];
          fVar5 = pfVar14[4];
          fVar6 = pfVar14[3];
          fVar7 = pfVar14[5];
          fVar8 = pfVar14[3];
          if ((param_5 == 4) || (param_5 == 8)) {
            *param_1 = (float)(((float10)*pfVar14 - (float10)pfVar13[-4]) * fVar17 +
                              (float10)pfVar13[-4]);
            if (param_5 == 4) {
              fVar19 = (float10)DAT_00528634;
            }
            else {
              fVar19 = (float10)DAT_005265e8;
            }
          }
          else if (param_5 == 2) {
            *param_1 = DAT_00528630;
            fVar19 = ((float10)pfVar14[1] - (float10)pfVar13[-3]) * fVar17 + (float10)pfVar13[-3];
          }
          else {
            *param_1 = DAT_00528638;
            fVar19 = ((float10)pfVar14[1] - (float10)pfVar13[-3]) * fVar17 + (float10)pfVar13[-3];
          }
          param_1[1] = (float)fVar19;
          fVar19 = ((float10)pfVar14[3] - (float10)pfVar13[-1]) * fVar17 + (float10)pfVar13[-1];
          param_1[3] = (float)fVar19;
          fVar19 = (float10)1.0 / fVar19;
          param_1[2] = (float)fVar19;
          param_1[4] = (float)((((float10)fVar5 * (float10)fVar6 - (float10)fVar1 * (float10)fVar2)
                                * fVar17 + (float10)fVar1 * (float10)fVar2) * fVar19);
          param_1[5] = (float)((((float10)(fVar7 * fVar8) - (float10)(fVar3 * fVar4)) * fVar17 +
                               (float10)(fVar3 * fVar4)) * (float10)param_1[2]);
          uVar10 = __ftol();
          *(undefined1 *)((int)param_1 + 0x1a) = uVar10;
          uVar10 = __ftol();
          *(undefined1 *)((int)param_1 + 0x19) = uVar10;
          uVar10 = __ftol();
          *(undefined1 *)(param_1 + 6) = uVar10;
          uVar10 = __ftol();
          *(undefined1 *)((int)param_1 + 0x1b) = uVar10;
        }
        param_1 = param_1 + 8;
        iStack_1c = iStack_1c + 1;
      }
      pfVar13 = pfVar13 + 8;
      fVar17 = (float10)(double)fVar18;
      iStack_14 = iStack_14 + -1;
      bVar9 = (float10)0.0 <= fVar18;
    } while (iStack_14 != 0);
    if (iStack_1c < 3) {
      return 0;
    }
  }
  return iStack_1c;
}

