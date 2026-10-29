// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401a9b

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_00423820(float param_1,float param_2,float param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  char cVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  float *pfVar14;
  int iVar15;
  uint uVar16;
  float *pfVar17;
  int iVar18;
  int *piVar19;
  undefined1 *puVar20;
  bool bVar21;
  float10 fVar22;
  float fVar23;
  float fStack00000010;
  int iStack00000014;
  float fStack0000001c;
  float in_stack_00000020;
  int iStack00000024;
  float in_stack_00000058;
  float in_stack_00000064;
  float in_stack_00000068;
  float in_stack_0000006c;
  float *in_stack_00001c3c;
  float in_stack_00001c40;
  undefined4 in_stack_00001c44;
  float in_stack_00001c48;
  undefined4 in_stack_00001c4c;
  float *in_stack_00001c50;
  undefined4 *in_stack_00001c54;
  code *in_stack_00001c5c;
  
  FUN_004b3b20();
  _DAT_00523938 = *in_stack_00001c50;
  _DAT_0052393c = in_stack_00001c50[1];
  _DAT_00523940 = in_stack_00001c50[2];
  *in_stack_00001c3c = 0.0;
  in_stack_00001c3c[1] = 0.0;
  in_stack_00001c3c[2] = 0.0;
  DAT_00523944 = *in_stack_00001c50;
  DAT_00523948 = in_stack_00001c50[1];
  DAT_0052394c = in_stack_00001c50[2];
  _DAT_00523950 = *in_stack_00001c54;
  _DAT_00523954 = in_stack_00001c54[1];
  _DAT_00523958 = in_stack_00001c54[2];
  DAT_004cf658 = in_stack_00001c40;
  _DAT_004cf65c = in_stack_00001c44;
  _DAT_004cf660 = in_stack_00001c48;
  _DAT_004cf664 = in_stack_00001c4c;
  iVar7 = thunk_FUN_00425240();
  if (0 < iVar7) {
    param_1 = *in_stack_00001c50;
    param_2 = in_stack_00001c48 + in_stack_00001c50[1];
    pfVar14 = (float *)&stack0x00000a40;
    param_3 = in_stack_00001c50[2];
    iVar15 = iVar7;
    do {
      fVar23 = param_3 * *pfVar14 + param_1 * pfVar14[-2] + param_2 * pfVar14[-1] + pfVar14[1];
      if ((*(byte *)((int)pfVar14[2] + 0x18) & 0x80) != 0) {
        fVar23 = ABS(fVar23);
      }
      pfVar14[6] = fVar23;
      pfVar14 = pfVar14 + 9;
      iVar15 = iVar15 + -1;
    } while (iVar15 != 0);
    FUN_004b3c4e();
  }
  iStack00000024 = -1;
  iStack00000014 = 0;
  if (0 < iVar7) {
    pfVar14 = (float *)&stack0x00000a3c;
    do {
      fVar4 = DAT_0052394c;
      fVar1 = DAT_00523944;
      fVar23 = DAT_004cf658;
      if ((*pfVar14 < _DAT_004c760c) ||
         (((*(byte *)((int)pfVar14[3] + 0x18) & 0x80) != 0 && (_DAT_004c7608 < *pfVar14)))) {
        fVar2 = pfVar14[4];
        fVar3 = pfVar14[3];
        uVar8 = (*(byte *)((int)fVar3 + 0x18) & 0x40) >> 6;
        uVar9 = uVar8 + 3;
        if (uVar8 != 0xfffffffd) {
          uVar8 = 1;
          do {
            uVar16 = uVar8;
            if (uVar8 == uVar9) {
              uVar16 = 0;
            }
            pfVar17 = (float *)((uint)*(ushort *)((int)fVar3 + 0x10 + uVar16 * 2) * 0x10 +
                               (int)fVar2);
            param_1 = *pfVar17;
            param_2 = pfVar17[2];
            thunk_FUN_00452370();
            fVar5 = in_stack_00000068 * fVar4 + in_stack_00000064 * fVar1 + in_stack_0000006c;
            if ((fVar23 <= fVar5) ||
               ((_DAT_004c7084 < fVar5 && (iVar15 = thunk_FUN_004920f0(), iVar15 == 0))))
            goto LAB_00423be7;
            bVar21 = uVar8 < uVar9;
            uVar8 = uVar8 + 1;
          } while (bVar21);
        }
        cVar6 = FUN_004246b0();
        if (cVar6 == '\0') goto LAB_00423be7;
        if (_DAT_004c7604 < in_stack_00000020) {
          iStack00000024 = iStack00000014;
        }
        (&stack0x000001a8)[iStack00000014] = 2;
      }
      else {
LAB_00423be7:
        (&stack0x000001a8)[iStack00000014] = 0;
      }
      iStack00000014 = iStack00000014 + 1;
      pfVar14 = pfVar14 + 9;
    } while (iStack00000014 < iVar7);
  }
  iVar15 = iStack00000024;
  DAT_00523944 = DAT_00523944 + *in_stack_00001c3c;
  iVar10 = 0;
  iVar18 = 0;
  DAT_00523948 = DAT_00523948 + in_stack_00001c3c[1];
  iStack00000024 = -1;
  DAT_0052394c = DAT_0052394c + in_stack_00001c3c[2];
  if (0 < iVar7) {
    do {
      if ((&stack0x000001a8)[iVar10] == '\0') {
        iVar18 = iVar18 + 1;
      }
      iVar10 = iVar10 + 1;
    } while (iVar10 < iVar7);
    if (1 < iVar18) {
      fVar23 = 3.37e+38;
      fStack00000010 = 1.0;
      iStack00000014 = 0;
      puVar20 = &stack0x00000a48;
      do {
        if ((&stack0x000001a8)[iStack00000014] == '\0') {
          thunk_FUN_004228f0();
          thunk_FUN_004228f0();
          thunk_FUN_004228f0();
          iVar10 = thunk_FUN_00423310();
          if (iVar10 != 0) {
            thunk_FUN_00422fd0();
            fVar22 = (float10)thunk_FUN_004234e0();
            fVar1 = (float)fVar22;
            fVar4 = ABS(*(float *)(puVar20 + -0xc));
            fVar23 = fVar23 * fVar4;
            if (fVar23 <= fVar1) {
              if ((fVar1 == fVar23) && (fVar4 < fStack00000010)) {
                iStack00000024 = iStack00000014;
                fStack00000010 = fVar4;
              }
            }
            else {
              iStack00000024 = iStack00000014;
              fVar23 = fVar1;
              fStack00000010 = fVar4;
            }
          }
        }
        iStack00000014 = iStack00000014 + 1;
        puVar20 = puVar20 + 0x24;
      } while (iStack00000014 < iVar7);
    }
  }
  fStack0000001c = 1.4013e-45;
  for (iVar10 = (iStack00000024 < 0) - 1; iVar10 < iVar7; iVar10 = iVar10 + 1) {
    iVar18 = iStack00000024;
    if (iVar10 != -1) {
      iVar18 = iVar10;
    }
    cVar6 = (&stack0x000001a8)[iVar18];
    *(undefined4 *)(&stack0x0000022c + iVar10 * 4) = 0;
    if (cVar6 == '\0') {
      (&stack0x000001a8)[iVar18] = 1;
      iVar18 = thunk_FUN_004228f0();
      iVar11 = thunk_FUN_004228f0();
      iVar12 = thunk_FUN_004228f0();
      iVar13 = thunk_FUN_00423310();
      if (iVar13 != 0) {
        if (0 < iVar11) {
          pfVar14 = (float *)&stack0x000000f0;
          do {
            iVar11 = iVar11 + -1;
            pfVar14[-2] = pfVar14[-2] - *in_stack_00001c3c;
            pfVar14[-1] = pfVar14[-1] - in_stack_00001c3c[1];
            *pfVar14 = *pfVar14 - in_stack_00001c3c[2];
            pfVar14 = pfVar14 + 3;
          } while (iVar11 != 0);
        }
        if (0 < iVar18) {
          pfVar14 = (float *)&stack0x00000090;
          do {
            iVar18 = iVar18 + -1;
            pfVar14[-2] = pfVar14[-2] - *in_stack_00001c3c;
            pfVar14[-1] = pfVar14[-1] - in_stack_00001c3c[1];
            *pfVar14 = *pfVar14 - in_stack_00001c3c[2];
            pfVar14 = pfVar14 + 3;
          } while (iVar18 != 0);
        }
        if (0 < iVar12) {
          pfVar14 = (float *)&stack0x00000150;
          do {
            iVar12 = iVar12 + -1;
            pfVar14[-2] = pfVar14[-2] - *in_stack_00001c3c;
            pfVar14[-1] = pfVar14[-1] - in_stack_00001c3c[1];
            *pfVar14 = *pfVar14 - in_stack_00001c3c[2];
            pfVar14 = pfVar14 + 3;
          } while (iVar12 != 0);
        }
        thunk_FUN_00422fd0();
        *(undefined4 *)(&stack0x0000022c + iVar10 * 4) = 1;
        if (-1 < iVar10) {
          pfVar14 = (float *)&stack0x0000042c;
          piVar19 = (int *)&stack0x00000228;
          iVar18 = iVar10 + 1;
          do {
            if (((*piVar19 != 0) &&
                (fVar23 = param_1 * *pfVar14 + param_3 * pfVar14[2], fVar23 < (float)_DAT_004c7280))
               && ((float)_DAT_004c75f8 < fVar23)) {
              fVar23 = pfVar14[2];
              fVar1 = -*pfVar14;
              if (fVar23 * param_1 + fVar1 * param_3 < _DAT_004c7084) {
                param_1 = -fVar23;
                param_3 = -fVar1;
                param_2 = 0.0;
              }
              else {
                param_2 = 0.0;
                param_1 = fVar23;
                param_3 = fVar1;
              }
            }
            piVar19 = piVar19 + 1;
            pfVar14 = pfVar14 + 3;
            iVar18 = iVar18 + -1;
          } while (iVar18 != 0);
        }
        iVar18 = iVar10 * 0xc;
        *(float *)(&stack0x00000438 + iVar18) = param_1;
        *(float *)(&stack0x0000043c + iVar18) = param_2;
        *(float *)(&stack0x00000440 + iVar18) = param_3;
        fVar22 = (float10)thunk_FUN_004234e0();
        *in_stack_00001c3c = (float)((float10)param_1 * fVar22 + (float10)*in_stack_00001c3c);
        in_stack_00001c3c[1] = (float)((float10)param_2 * fVar22 + (float10)in_stack_00001c3c[1]);
        in_stack_00001c3c[2] = (float)((float10)param_3 * fVar22 + (float10)in_stack_00001c3c[2]);
        (*in_stack_00001c5c)();
        fStack0000001c = 0.0;
      }
    }
  }
  DAT_004cf658 = in_stack_00001c40 - _DAT_004c707c;
  iVar10 = 0;
  if (0 < iVar7) {
    do {
      thunk_FUN_004228f0();
      thunk_FUN_004228f0();
      iVar18 = thunk_FUN_00423310();
      if (iVar18 != 0) {
        return 0;
      }
      iVar10 = iVar10 + 1;
    } while (iVar10 < iVar7);
  }
  DAT_00523944 = *in_stack_00001c50 + *in_stack_00001c3c;
  DAT_00523948 = in_stack_00001c50[1] + in_stack_00001c3c[1];
  DAT_0052394c = in_stack_00001c50[2] + in_stack_00001c3c[2];
  if (-1 < iVar15) {
    cVar6 = FUN_004246b0();
    if (cVar6 != '\0') {
      in_stack_00001c3c[1] = in_stack_00001c3c[1] - in_stack_00000058;
      (*in_stack_00001c5c)();
      goto LAB_00424353;
    }
    (&stack0x000001a8)[iVar15] = 1;
  }
  iVar15 = 0;
  if (0 < iVar7) {
    do {
      if (((&stack0x000001a8)[iVar15] == '\x02') && (cVar6 = FUN_004246b0(), cVar6 != '\0')) {
        in_stack_00001c3c[1] = in_stack_00001c3c[1] - fStack0000001c;
        DAT_00523948 = DAT_00523948 - fStack0000001c;
        (*in_stack_00001c5c)();
      }
      iVar15 = iVar15 + 1;
    } while (iVar15 < iVar7);
  }
LAB_00424353:
  DAT_004cf658 = in_stack_00001c40;
  if (in_stack_00001c40 + in_stack_00001c40 <=
      SQRT(*in_stack_00001c3c * *in_stack_00001c3c +
           in_stack_00001c3c[1] * in_stack_00001c3c[1] + in_stack_00001c3c[2] * in_stack_00001c3c[2]
          )) {
    return 0;
  }
  return 1;
}


