// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004020d6

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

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
  float10 fVar9;
  bool bVar10;
  undefined1 uVar11;
  int iVar12;
  int iVar13;
  float *pfVar14;
  float *pfVar15;
  float *pfVar16;
  float *pfVar17;
  float10 fVar18;
  float10 fVar19;
  float10 fVar20;
  int iStack_1c;
  int iStack_14;
  
  iVar12 = 0;
  iStack_1c = 0;
  fVar18 = (float10)*param_2 * (float10)*param_4 + (float10)param_2[1] * (float10)param_4[1] +
           (float10)param_4[2];
  if (param_3 < 1) {
    iStack_1c = 0;
  }
  else {
    pfVar14 = param_2 + 4;
    iStack_14 = param_3;
    bVar10 = (float10)_DAT_004c7280 <= fVar18;
    do {
      iVar12 = iVar12 + 1;
      pfVar15 = param_2;
      if (iVar12 != param_3) {
        pfVar15 = pfVar14 + 4;
      }
      if (bVar10 != false) {
        pfVar16 = pfVar14 + -4;
        pfVar17 = param_1;
        for (iVar13 = 8; iVar13 != 0; iVar13 = iVar13 + -1) {
          *pfVar17 = *pfVar16;
          pfVar16 = pfVar16 + 1;
          pfVar17 = pfVar17 + 1;
        }
        iStack_1c = iStack_1c + 1;
        param_1 = param_1 + 8;
      }
      fVar19 = (float10)*pfVar15 * (float10)*param_4 + (float10)pfVar15[1] * (float10)param_4[1] +
               (float10)param_4[2];
      fVar9 = (float10)_DAT_004c7280;
      if (bVar10 != fVar9 <= fVar19) {
        if ((float10)_DAT_004c7280 < fVar18) {
          thunk_FUN_00439e10(param_1,pfVar15,pfVar14 + -4,(float)(fVar19 / (fVar19 - fVar18)),
                             param_5);
        }
        else {
          fVar18 = fVar18 / (fVar18 - fVar19);
          fVar1 = pfVar14[-1];
          fVar2 = *pfVar14;
          fVar3 = pfVar14[1];
          fVar4 = pfVar14[-1];
          fVar5 = pfVar15[4];
          fVar6 = pfVar15[3];
          fVar7 = pfVar15[5];
          fVar8 = pfVar15[3];
          if ((param_5 == 4) || (param_5 == 8)) {
            *param_1 = (float)(((float10)*pfVar15 - (float10)pfVar14[-4]) * fVar18 +
                              (float10)pfVar14[-4]);
            if (param_5 == 4) {
              fVar20 = (float10)DAT_00528634;
            }
            else {
              fVar20 = (float10)DAT_005265e8;
            }
          }
          else if (param_5 == 2) {
            *param_1 = DAT_00528630;
            fVar20 = ((float10)pfVar15[1] - (float10)pfVar14[-3]) * fVar18 + (float10)pfVar14[-3];
          }
          else {
            *param_1 = DAT_00528638;
            fVar20 = ((float10)pfVar15[1] - (float10)pfVar14[-3]) * fVar18 + (float10)pfVar14[-3];
          }
          param_1[1] = (float)fVar20;
          fVar20 = ((float10)pfVar15[3] - (float10)pfVar14[-1]) * fVar18 + (float10)pfVar14[-1];
          param_1[3] = (float)fVar20;
          fVar20 = (float10)_DAT_004c707c / fVar20;
          param_1[2] = (float)fVar20;
          param_1[4] = (float)((((float10)fVar5 * (float10)fVar6 - (float10)fVar1 * (float10)fVar2)
                                * fVar18 + (float10)fVar1 * (float10)fVar2) * fVar20);
          param_1[5] = (float)((((float10)(fVar7 * fVar8) - (float10)(fVar3 * fVar4)) * fVar18 +
                               (float10)(fVar3 * fVar4)) * (float10)param_1[2]);
          uVar11 = __ftol();
          *(undefined1 *)((int)param_1 + 0x1a) = uVar11;
          uVar11 = __ftol();
          *(undefined1 *)((int)param_1 + 0x19) = uVar11;
          uVar11 = __ftol();
          *(undefined1 *)(param_1 + 6) = uVar11;
          uVar11 = __ftol();
          *(undefined1 *)((int)param_1 + 0x1b) = uVar11;
        }
        param_1 = param_1 + 8;
        iStack_1c = iStack_1c + 1;
      }
      pfVar14 = pfVar14 + 8;
      fVar18 = (float10)(double)fVar19;
      iStack_14 = iStack_14 + -1;
      bVar10 = fVar9 <= fVar19;
    } while (iStack_14 != 0);
    if (iStack_1c < 3) {
      return 0;
    }
  }
  return iStack_1c;
}


