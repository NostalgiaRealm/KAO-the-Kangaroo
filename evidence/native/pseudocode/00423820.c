// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00423820

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */

undefined4
FUN_00423820(float *result,float radius,float height,float step,float bottom,float *current,
            float *previous,uint flags,void *callback)

{
  char *pcVar1;
  float fVar2;
  char cVar3;
  int iVar4;
  float *pfVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  float *pfVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  float fVar14;
  float *pfVar15;
  int *piVar16;
  uint uVar17;
  ushort *puVar18;
  undefined1 *puVar19;
  bool bVar20;
  float10 fVar21;
  float fStack_1c38;
  float fStack_1c34;
  float fStack_1c30;
  float fStack_1c2c;
  float fStack_1c28;
  int iStack_1c24;
  int iStack_1c20;
  float fStack_1c1c;
  float fStack_1c18;
  int iStack_1c14;
  float fStack_1c10;
  float fStack_1c0c;
  float fStack_1c08;
  uint uStack_1c04;
  float fStack_1c00;
  float fStack_1bfc;
  float afStack_1bf8 [4];
  undefined4 uStack_1be8;
  float fStack_1be4;
  float fStack_1be0;
  float fStack_1bdc;
  float fStack_1bd8;
  float fStack_1bd4;
  float fStack_1bd0;
  float fStack_1bcc;
  float afStack_1bc8 [3];
  float fStack_1bbc;
  float fStack_1bb8;
  float fStack_1bb4;
  undefined1 auStack_1bb0 [8];
  float afStack_1ba8 [22];
  undefined1 auStack_1b50 [8];
  float afStack_1b48 [22];
  undefined1 auStack_1af0 [8];
  float afStack_1ae8 [22];
  char acStack_1a90 [128];
  int aiStack_1a10 [129];
  float afStack_180c [3];
  float afStack_1800 [384];
  undefined1 auStack_1200 [4];
  float fStack_11fc;
  float afStack_11f8 [2];
  int aiStack_11f0 [1147];
  undefined4 uStack_4;
  
  uStack_4 = 0x42382a;
  _DAT_00523938 = *current;
  _DAT_0052393c = current[1];
  _DAT_00523940 = current[2];
  *result = 0.0;
  result[1] = 0.0;
  result[2] = 0.0;
  DAT_004cf658 = radius;
  _DAT_004cf65c = height;
  _DAT_004cf660 = step;
  _DAT_004cf664 = bottom;
  DAT_00523944 = *current;
  fVar14 = (height - bottom) * _DAT_004c714c;
  DAT_00523948 = current[1];
  DAT_0052394c = current[2];
  fStack_1bb8 = (DAT_00523948 + height) - fVar14;
  _DAT_00523950 = *previous;
  _DAT_00523954 = previous[1];
  _DAT_00523958 = previous[2];
  fStack_1bbc = DAT_00523944;
  fStack_1bb4 = DAT_0052394c;
  iVar4 = thunk_FUN_00425240(auStack_1200,0x80,&fStack_1bbc,fVar14 + radius,flags);
  iStack_1c20 = iVar4;
  if (0 < iVar4) {
    fStack_1c34 = *current;
    fStack_1c30 = step + current[1];
    pfVar10 = afStack_11f8;
    fStack_1c2c = current[2];
    iVar11 = iVar4;
    do {
      fVar14 = fStack_1c2c * *pfVar10 + fStack_1c34 * pfVar10[-2] + fStack_1c30 * pfVar10[-1] +
               pfVar10[1];
      if ((*(byte *)((int)pfVar10[2] + 0x18) & 0x80) != 0) {
        fVar14 = ABS(fVar14);
      }
      pfVar10[6] = fVar14;
      pfVar10 = pfVar10 + 9;
      iVar11 = iVar11 + -1;
    } while (iVar11 != 0);
    FUN_004b3c4e(auStack_1200,iVar4,0x24,&LAB_00402f13);
  }
  iStack_1c14 = -1;
  iStack_1c24 = 0;
  if (0 < iVar4) {
    pfVar10 = &fStack_11fc;
    do {
      if ((*pfVar10 < _DAT_004c760c) ||
         (((*(byte *)((int)pfVar10[3] + 0x18) & 0x80) != 0 && (_DAT_004c7608 < *pfVar10)))) {
        fStack_1bdc = pfVar10[4];
        fStack_1bd8 = pfVar10[3];
        fStack_1c00 = DAT_00523944;
        fStack_1c1c = DAT_004cf658;
        fStack_1bfc = DAT_0052394c;
        fStack_1c28 = (float)(uint)(_DAT_004c7084 < *pfVar10);
        uStack_1c04 = ((*(byte *)((int)fStack_1bd8 + 0x18) & 0x40) >> 6) + 3;
        if (uStack_1c04 != 0) {
          puVar18 = (ushort *)((int)fStack_1bd8 + 0x10);
          fVar14 = fStack_1bdc;
          uVar17 = 1;
          do {
            fVar2 = fStack_1bdc;
            uVar12 = uVar17;
            if (uVar17 == uStack_1c04) {
              uVar12 = 0;
            }
            pfVar5 = (float *)((uint)*puVar18 * 0x10 + (int)fVar14);
            fStack_1c10 = *pfVar5;
            fStack_1c0c = pfVar5[2];
            pfVar5 = (float *)((uint)*(ushort *)((int)fStack_1bd8 + 0x10 + uVar12 * 2) * 0x10 +
                              (int)fStack_1bdc);
            fStack_1c34 = *pfVar5;
            fStack_1c30 = pfVar5[2];
            if (fStack_1c28 == 0.0) {
              pfVar5 = &fStack_1c10;
              pfVar15 = &fStack_1c34;
            }
            else {
              pfVar5 = &fStack_1c34;
              pfVar15 = &fStack_1c10;
            }
            thunk_FUN_00452370(&fStack_1bd4,pfVar15,pfVar5);
            fVar14 = fStack_1bd0 * fStack_1bfc + fStack_1bd4 * fStack_1c00 + fStack_1bcc;
            if (fStack_1c1c <= fVar14) goto LAB_00423be7;
            if (_DAT_004c7084 < fVar14) {
              afStack_1bc8[0] = fStack_1c00;
              afStack_1bc8[2] = fStack_1bfc;
              afStack_1bf8[0] = fStack_1c10;
              afStack_1bf8[2] = fStack_1c0c;
              afStack_1bf8[3] = fStack_1c34;
              fStack_1be4 = fStack_1c30;
              afStack_1bc8[1] = 0.0;
              afStack_1bf8[1] = 0.0;
              uStack_1be8 = 0;
              iVar4 = thunk_FUN_004920f0(afStack_1bf8,afStack_1bf8 + 3,afStack_1bc8,fStack_1c1c);
              if (iVar4 == 0) goto LAB_00423be7;
            }
            puVar18 = puVar18 + 1;
            bVar20 = uVar17 < uStack_1c04;
            fVar14 = fVar2;
            uVar17 = uVar17 + 1;
          } while (bVar20);
        }
        iVar4 = iStack_1c24;
        cVar3 = FUN_004246b0(pfVar10 + -1,0,&fStack_1c18);
        iStack_1c24 = iVar4;
        if (cVar3 == '\0') goto LAB_00423be7;
        if (_DAT_004c7604 < fStack_1c18) {
          iStack_1c14 = iVar4;
        }
        acStack_1a90[iVar4] = '\x02';
      }
      else {
LAB_00423be7:
        acStack_1a90[iStack_1c24] = '\0';
      }
      iStack_1c24 = iStack_1c24 + 1;
      pfVar10 = pfVar10 + 9;
      iVar4 = iStack_1c20;
    } while (iStack_1c24 < iStack_1c20);
  }
  DAT_00523944 = DAT_00523944 + *result;
  iVar11 = 0;
  uStack_1c04 = iStack_1c14;
  iVar13 = 0;
  DAT_00523948 = DAT_00523948 + result[1];
  iStack_1c14 = -1;
  DAT_0052394c = DAT_0052394c + result[2];
  if (0 < iVar4) {
    do {
      if (acStack_1a90[iVar11] == '\0') {
        iVar13 = iVar13 + 1;
      }
      iVar11 = iVar11 + 1;
    } while (iVar11 < iStack_1c20);
    if (1 < iVar13) {
      fStack_1c38 = 3.37e+38;
      fStack_1c28 = 1.0;
      iStack_1c24 = 0;
      piVar16 = aiStack_11f0;
      do {
        if (acStack_1a90[iStack_1c24] == '\0') {
          fStack_1c18 = (float)(((*(byte *)(*piVar16 + 0x18) & 0x40) >> 6) + 3);
          uVar6 = thunk_FUN_004228f0(auStack_1b50,*piVar16,piVar16[1],DAT_00523948 + _DAT_004cf660,
                                     DAT_00523948 + _DAT_004cf65c);
          uVar7 = thunk_FUN_004228f0(auStack_1bb0,*piVar16,piVar16[1],DAT_00523948 + _DAT_004cf664,
                                     DAT_00523948 + _DAT_004cf660);
          fStack_1c18 = (float)thunk_FUN_004228f0(auStack_1af0,*piVar16,piVar16[1],
                                                  DAT_00523948 + _DAT_004cf664,
                                                  DAT_00523948 + _DAT_004cf65c);
          afStack_1bf8[1] = 0.0;
          afStack_1bf8[2] = 0.0;
          afStack_1bf8[0] = 0.0;
          iVar4 = thunk_FUN_00423310(auStack_1b50,uVar6,auStack_1bb0,uVar7,afStack_1bf8);
          if (iVar4 != 0) {
            thunk_FUN_00422fd0(afStack_1bf8 + 3,auStack_1af0,fStack_1c18,piVar16 + -4,
                               *(byte *)(*piVar16 + 0x18) >> 7);
            fVar21 = (float10)thunk_FUN_004234e0(afStack_1bf8 + 3,auStack_1b50,uVar6,auStack_1bb0,
                                                 uVar7);
            fStack_1c18 = (float)fVar21;
            fVar14 = ABS((float)piVar16[-3]);
            fStack_1c38 = fStack_1c38 * fVar14;
            if (fStack_1c38 <= fStack_1c18) {
              if ((fStack_1c18 == fStack_1c38) && (fVar14 < fStack_1c28)) {
                iStack_1c14 = iStack_1c24;
                fStack_1c28 = fVar14;
              }
            }
            else {
              iStack_1c14 = iStack_1c24;
              fStack_1c38 = fStack_1c18;
              fStack_1c28 = fVar14;
            }
          }
        }
        iStack_1c24 = iStack_1c24 + 1;
        piVar16 = piVar16 + 9;
      } while (iStack_1c24 < iStack_1c20);
    }
  }
  fStack_1c1c = 1.4013e-45;
  iVar4 = (iStack_1c14 < 0) - 1;
  aiStack_1a10[0] = 0;
  if (iVar4 < iStack_1c20) {
    do {
      iVar11 = iStack_1c14;
      if (iVar4 != -1) {
        iVar11 = iVar4;
      }
      cVar3 = acStack_1a90[iVar11];
      aiStack_1a10[iVar4 + 1] = 0;
      if (cVar3 == '\0') {
        acStack_1a90[iVar11] = '\x01';
        fStack_1c18 = (float)(((*(byte *)(aiStack_11f0[iVar11 * 9] + 0x18) & 0x40) >> 6) + 3);
        iVar13 = thunk_FUN_004228f0(auStack_1bb0,aiStack_11f0[iVar11 * 9],
                                    aiStack_11f0[iVar11 * 9 + 1],DAT_00523948 + _DAT_004cf660,
                                    DAT_00523948 + _DAT_004cf65c);
        fStack_1c28 = (float)thunk_FUN_004228f0(auStack_1b50,aiStack_11f0[iVar11 * 9],
                                                aiStack_11f0[iVar11 * 9 + 1],
                                                DAT_00523948 + _DAT_004cf664,
                                                DAT_00523948 + _DAT_004cf660);
        iVar8 = thunk_FUN_004228f0(auStack_1af0,aiStack_11f0[iVar11 * 9],
                                   aiStack_11f0[iVar11 * 9 + 1],DAT_00523948 + _DAT_004cf664,
                                   DAT_00523948 + _DAT_004cf65c);
        iVar9 = thunk_FUN_00423310(auStack_1bb0,iVar13,auStack_1b50,fStack_1c28,result);
        if (iVar9 != 0) {
          if (0 < (int)fStack_1c28) {
            pfVar10 = afStack_1b48;
            fVar14 = fStack_1c28;
            do {
              fVar14 = (float)((int)fVar14 + -1);
              pfVar10[-2] = pfVar10[-2] - *result;
              pfVar10[-1] = pfVar10[-1] - result[1];
              *pfVar10 = *pfVar10 - result[2];
              pfVar10 = pfVar10 + 3;
            } while (fVar14 != 0.0);
          }
          if (0 < iVar13) {
            pfVar10 = afStack_1ba8;
            iVar9 = iVar13;
            do {
              iVar9 = iVar9 + -1;
              pfVar10[-2] = pfVar10[-2] - *result;
              pfVar10[-1] = pfVar10[-1] - result[1];
              *pfVar10 = *pfVar10 - result[2];
              pfVar10 = pfVar10 + 3;
            } while (iVar9 != 0);
          }
          if (0 < iVar8) {
            pfVar10 = afStack_1ae8;
            iVar9 = iVar8;
            do {
              iVar9 = iVar9 + -1;
              pfVar10[-2] = pfVar10[-2] - *result;
              pfVar10[-1] = pfVar10[-1] - result[1];
              *pfVar10 = *pfVar10 - result[2];
              pfVar10 = pfVar10 + 3;
            } while (iVar9 != 0);
          }
          thunk_FUN_00422fd0(&fStack_1c34,auStack_1af0,iVar8,auStack_1200 + iVar11 * 0x24,
                             *(byte *)(aiStack_11f0[iVar11 * 9] + 0x18) >> 7);
          aiStack_1a10[iVar4 + 1] = 1;
          if (-1 < iVar4) {
            pfVar10 = afStack_180c;
            piVar16 = aiStack_1a10;
            iVar8 = iVar4 + 1;
            do {
              if (((*piVar16 != 0) &&
                  (fVar14 = fStack_1c34 * *pfVar10 + fStack_1c2c * pfVar10[2],
                  fVar14 < (float)_DAT_004c7280)) && ((float)_DAT_004c75f8 < fVar14)) {
                fStack_1c10 = pfVar10[2];
                fStack_1c0c = 0.0;
                fStack_1c08 = -*pfVar10;
                if (fStack_1c10 * fStack_1c34 + fStack_1c08 * fStack_1c2c < _DAT_004c7084) {
                  fStack_1c34 = -fStack_1c10;
                  fStack_1c2c = -fStack_1c08;
                  fStack_1c30 = 0.0;
                }
                else {
                  fStack_1c30 = 0.0;
                  fStack_1c34 = fStack_1c10;
                  fStack_1c2c = fStack_1c08;
                }
              }
              piVar16 = piVar16 + 1;
              pfVar10 = pfVar10 + 3;
              iVar8 = iVar8 + -1;
            } while (iVar8 != 0);
          }
          afStack_1800[iVar4 * 3] = fStack_1c34;
          afStack_1800[iVar4 * 3 + 1] = fStack_1c30;
          afStack_1800[iVar4 * 3 + 2] = fStack_1c2c;
          fVar21 = (float10)thunk_FUN_004234e0(&fStack_1c34,auStack_1bb0,iVar13,auStack_1b50,
                                               fStack_1c28);
          *result = (float)((float10)fStack_1c34 * fVar21 + (float10)*result);
          result[1] = (float)((float10)fStack_1c30 * fVar21 + (float10)result[1]);
          result[2] = (float)((float10)fStack_1c2c * fVar21 + (float10)result[2]);
          (*callback)(auStack_1200 + iVar11 * 0x24,&fStack_1c34,fStack_1c1c);
          fStack_1c1c = 0.0;
        }
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < iStack_1c20);
  }
  DAT_004cf658 = radius - _DAT_004c707c;
  iVar4 = 0;
  if (0 < iStack_1c20) {
    piVar16 = aiStack_11f0;
    do {
      uVar6 = thunk_FUN_004228f0(auStack_1bb0,*piVar16,piVar16[1],DAT_00523948 + _DAT_004cf660,
                                 DAT_00523948 + _DAT_004cf65c);
      uVar7 = thunk_FUN_004228f0(auStack_1af0,*piVar16,piVar16[1],DAT_00523948 + _DAT_004cf664,
                                 DAT_00523948 + _DAT_004cf660);
      iVar11 = thunk_FUN_00423310(auStack_1bb0,uVar6,auStack_1af0,uVar7,result);
      if (iVar11 != 0) {
        return 0;
      }
      iVar4 = iVar4 + 1;
      piVar16 = piVar16 + 9;
    } while (iVar4 < iStack_1c20);
  }
  DAT_00523944 = *current + *result;
  DAT_00523948 = current[1] + result[1];
  DAT_0052394c = current[2] + result[2];
  if (-1 < (int)uStack_1c04) {
    pcVar1 = acStack_1a90 + uStack_1c04;
    iVar4 = uStack_1c04 * 0x24;
    cVar3 = FUN_004246b0(auStack_1200 + iVar4,pcVar1,&fStack_1be0);
    if (cVar3 != '\0') {
      result[1] = result[1] - fStack_1be0;
      (*callback)(auStack_1200 + iVar4,0,2);
      goto LAB_00424353;
    }
    *pcVar1 = '\x01';
  }
  iVar4 = 0;
  if (0 < iStack_1c20) {
    puVar19 = auStack_1200;
    do {
      if ((acStack_1a90[iVar4] == '\x02') &&
         (cVar3 = FUN_004246b0(puVar19,acStack_1a90 + iVar4,&fStack_1c1c), cVar3 != '\0')) {
        result[1] = result[1] - fStack_1c1c;
        DAT_00523948 = DAT_00523948 - fStack_1c1c;
        (*callback)(puVar19,0,2);
      }
      iVar4 = iVar4 + 1;
      puVar19 = puVar19 + 0x24;
    } while (iVar4 < iStack_1c20);
  }
LAB_00424353:
  DAT_004cf658 = radius;
  if (radius + radius <= SQRT(*result * *result + result[1] * result[1] + result[2] * result[2])) {
    return 0;
  }
  return 1;
}


