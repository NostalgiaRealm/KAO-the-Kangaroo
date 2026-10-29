/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00426aa0 FUN_00426aa0
 * Signature and identifiers may be inferred. Body: 00426aa0-00426db2
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00426aa0(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  short sVar4;
  float10 fVar5;
  float local_14;
  float local_10;
  float local_4;
  
  fVar1 = SQRT((DAT_00524850 - DAT_00578d24) * (DAT_00524850 - DAT_00578d24) +
               (DAT_00524858 - DAT_00578d2c) * (DAT_00524858 - DAT_00578d2c));
  fVar3 = DAT_0052490c;
  if (1e-05 < ABS(fVar1 - _DAT_00524894)) {
    local_4 = DAT_0052490c;
    fVar3 = local_4;
    if (_DAT_00524894 <= fVar1) {
      do {
        local_4 = fVar3;
        local_14 = local_4 - 0.01;
        if (local_14 < 0.0) {
          DAT_00524838 = 0;
          return;
        }
        thunk_FUN_00450fd0(DAT_00524838 + 0x40,&DAT_00524850,local_14);
        fVar3 = local_14;
      } while (_DAT_00524894 <=
               SQRT((DAT_00524850 - DAT_00578d24) * (DAT_00524850 - DAT_00578d24) +
                    (DAT_00524858 - DAT_00578d2c) * (DAT_00524858 - DAT_00578d2c)));
    }
    else {
      do {
        local_4 = fVar3;
        local_14 = local_4 + 0.001;
        if ((float)*(uint *)(DAT_00524838 + 0x44) < local_14) {
          DAT_00524838 = 0;
          return;
        }
        thunk_FUN_00450fd0(DAT_00524838 + 0x40,&DAT_00524850,local_14);
        fVar3 = local_14;
      } while (SQRT((DAT_00524850 - DAT_00578d24) * (DAT_00524850 - DAT_00578d24) +
                    (DAT_00524858 - DAT_00578d2c) * (DAT_00524858 - DAT_00578d2c)) <= _DAT_00524894)
      ;
    }
    local_10 = local_14;
    if (local_14 <= local_4) {
      local_14 = local_4;
    }
    else {
      local_10 = local_4;
    }
    thunk_FUN_00426e90(s_while__true__004cf81c);
    do {
      fVar1 = (local_14 + local_10) * 0.5;
      thunk_FUN_00450fd0(DAT_00524838 + 0x40,&DAT_00524850,fVar1);
      fVar2 = SQRT((DAT_00524850 - DAT_00578d24) * (DAT_00524850 - DAT_00578d24) +
                   (DAT_00524858 - DAT_00578d2c) * (DAT_00524858 - DAT_00578d2c));
      fVar3 = DAT_0052490c;
      if (ABS(fVar2 - _DAT_00524894) < 1e-05) break;
      fVar3 = fVar1;
      if (fVar2 < _DAT_00524894) {
        fVar3 = local_14;
        local_10 = fVar1;
      }
      local_14 = fVar3;
      fVar3 = fVar1;
    } while (0.0001 <= ABS(local_10 - local_14));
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

