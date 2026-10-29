/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040312a thunk_FUN_00426aa0
 * Signature and identifiers may be inferred. Body: 0040312a-0040312e
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00426aa0(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  short sVar4;
  float10 fVar5;
  float fStack_14;
  float fStack_10;
  float fStack_4;
  
  fVar1 = SQRT((DAT_00524850 - DAT_00578d24) * (DAT_00524850 - DAT_00578d24) +
               (DAT_00524858 - DAT_00578d2c) * (DAT_00524858 - DAT_00578d2c));
  fVar3 = DAT_0052490c;
  if (1e-05 < ABS(fVar1 - _DAT_00524894)) {
    fStack_4 = DAT_0052490c;
    fVar3 = fStack_4;
    if (_DAT_00524894 <= fVar1) {
      do {
        fStack_4 = fVar3;
        fStack_14 = fStack_4 - 0.01;
        if (fStack_14 < 0.0) {
          DAT_00524838 = 0;
          return;
        }
        thunk_FUN_00450fd0(DAT_00524838 + 0x40,&DAT_00524850,fStack_14);
        fVar3 = fStack_14;
      } while (_DAT_00524894 <=
               SQRT((DAT_00524850 - DAT_00578d24) * (DAT_00524850 - DAT_00578d24) +
                    (DAT_00524858 - DAT_00578d2c) * (DAT_00524858 - DAT_00578d2c)));
    }
    else {
      do {
        fStack_4 = fVar3;
        fStack_14 = fStack_4 + 0.001;
        if ((float)*(uint *)(DAT_00524838 + 0x44) < fStack_14) {
          DAT_00524838 = 0;
          return;
        }
        thunk_FUN_00450fd0(DAT_00524838 + 0x40,&DAT_00524850,fStack_14);
        fVar3 = fStack_14;
      } while (SQRT((DAT_00524850 - DAT_00578d24) * (DAT_00524850 - DAT_00578d24) +
                    (DAT_00524858 - DAT_00578d2c) * (DAT_00524858 - DAT_00578d2c)) <= _DAT_00524894)
      ;
    }
    fStack_10 = fStack_14;
    if (fStack_14 <= fStack_4) {
      fStack_14 = fStack_4;
    }
    else {
      fStack_10 = fStack_4;
    }
    thunk_FUN_00426e90(s_while__true__004cf81c);
    do {
      fVar1 = (fStack_14 + fStack_10) * 0.5;
      thunk_FUN_00450fd0(DAT_00524838 + 0x40,&DAT_00524850,fVar1);
      fVar2 = SQRT((DAT_00524850 - DAT_00578d24) * (DAT_00524850 - DAT_00578d24) +
                   (DAT_00524858 - DAT_00578d2c) * (DAT_00524858 - DAT_00578d2c));
      fVar3 = DAT_0052490c;
      if (ABS(fVar2 - _DAT_00524894) < 1e-05) break;
      fVar3 = fVar1;
      if (fVar2 < _DAT_00524894) {
        fVar3 = fStack_14;
        fStack_10 = fVar1;
      }
      fStack_14 = fVar3;
      fVar3 = fVar1;
    } while (0.0001 <= ABS(fStack_10 - fStack_14));
  }
  DAT_0052490c = fVar3;
  fVar5 = (float10)DAT_00524850 - (float10)DAT_005248c0;
  DAT_00524910 = DAT_00524850;
  DAT_00524914 = DAT_00524854;
  DAT_00524918 = DAT_00524858;
  fVar1 = (float)((float10)DAT_00524858 - (float10)DAT_005248c8);
  if ((float10)0.0 <
      fVar5 * fVar5 +
      ((float10)DAT_00524854 - (float10)DAT_005248c4) *
      ((float10)DAT_00524854 - (float10)DAT_005248c4) +
      ((float10)DAT_00524858 - (float10)DAT_005248c8) * (float10)fVar1) {
    fpatan(fVar5,(float10)fVar1);
    sVar4 = __ftol();
    DAT_0052491c._0_2_ = -0x8000 - sVar4;
    DAT_0052492c._0_2_ = -0x8000 - sVar4;
    return;
  }
  DAT_0052492c._0_2_ = (short)DAT_0052491c;
  return;
}

