// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040276b

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004abbe0(float *param_1)

{
  int iVar1;
  float *pfVar2;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  iVar1 = DAT_00635748 + DAT_00635738;
  fStack_10 = _DAT_004c7838;
  fStack_18 = 3.37e+38;
  fStack_14 = 3.37e+38;
  fStack_c = -3.37e+38;
  fStack_8 = -3.37e+38;
  fStack_4 = -3.37e+38;
  if (iVar1 != 0) {
    pfVar2 = (float *)(DAT_0063573c + 0xc);
    do {
      if (pfVar2[-2] <= fStack_18) {
        fStack_18 = pfVar2[-2];
      }
      if (pfVar2[-1] <= fStack_14) {
        fStack_14 = pfVar2[-1];
      }
      if (*pfVar2 <= fStack_10) {
        fStack_10 = *pfVar2;
      }
      if (fStack_c <= pfVar2[1]) {
        fStack_c = pfVar2[1];
      }
      if (fStack_8 <= pfVar2[2]) {
        fStack_8 = pfVar2[2];
      }
      if (fStack_4 <= pfVar2[3]) {
        fStack_4 = pfVar2[3];
      }
      pfVar2 = pfVar2 + 0x80;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  if (DAT_00635740 != 0) {
    pfVar2 = (float *)(DAT_00635744 + 0xc);
    iVar1 = DAT_00635740;
    do {
      if (pfVar2[-2] <= fStack_18) {
        fStack_18 = pfVar2[-2];
      }
      if (pfVar2[-1] <= fStack_14) {
        fStack_14 = pfVar2[-1];
      }
      if (*pfVar2 <= fStack_10) {
        fStack_10 = *pfVar2;
      }
      if (fStack_c <= pfVar2[1]) {
        fStack_c = pfVar2[1];
      }
      if (fStack_8 <= pfVar2[2]) {
        fStack_8 = pfVar2[2];
      }
      if (fStack_4 <= pfVar2[3]) {
        fStack_4 = pfVar2[3];
      }
      pfVar2 = pfVar2 + 0x80;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  if (DAT_00635750 != 0) {
    pfVar2 = (float *)(DAT_00635754 + 0xc);
    iVar1 = DAT_00635750;
    do {
      if (pfVar2[-2] <= fStack_18) {
        fStack_18 = pfVar2[-2];
      }
      if (pfVar2[-1] <= fStack_14) {
        fStack_14 = pfVar2[-1];
      }
      if (*pfVar2 <= fStack_10) {
        fStack_10 = *pfVar2;
      }
      thunk_FUN_004abea0(&fStack_c,&fStack_c,pfVar2 + 1);
      pfVar2 = pfVar2 + 0x80;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  *param_1 = (fStack_c + fStack_18) * _DAT_004c714c;
  param_1[1] = (fStack_8 + fStack_14) * _DAT_004c714c;
  param_1[2] = (fStack_4 + fStack_10) * _DAT_004c714c;
  return;
}


