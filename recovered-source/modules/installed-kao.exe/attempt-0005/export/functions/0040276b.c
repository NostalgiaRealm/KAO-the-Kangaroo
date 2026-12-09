/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040276b thunk_FUN_004abbe0
 * Signature and identifiers may be inferred. Body: 0040276b-0040276f
 * Decompiler message: 
 */

void thunk_FUN_004abbe0(float *param_1)

{
  float fVar1;
  int iVar2;
  float *pfVar3;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  fVar1 = 3.37e+38;
  iVar2 = DAT_00635748 + DAT_00635738;
  fStack_10 = 3.37e+38;
  fStack_18 = 3.37e+38;
  fStack_14 = 3.37e+38;
  fStack_c = -3.37e+38;
  fStack_8 = -3.37e+38;
  fStack_4 = -3.37e+38;
  if (iVar2 != 0) {
    pfVar3 = (float *)(DAT_0063573c + 0xc);
    do {
      if (pfVar3[-2] <= fStack_18) {
        fStack_18 = pfVar3[-2];
      }
      if (pfVar3[-1] <= fStack_14) {
        fStack_14 = pfVar3[-1];
      }
      if (*pfVar3 <= fVar1) {
        fVar1 = *pfVar3;
      }
      if (fStack_c <= pfVar3[1]) {
        fStack_c = pfVar3[1];
      }
      if (fStack_8 <= pfVar3[2]) {
        fStack_8 = pfVar3[2];
      }
      if (fStack_4 <= pfVar3[3]) {
        fStack_4 = pfVar3[3];
      }
      pfVar3 = pfVar3 + 0x80;
      iVar2 = iVar2 + -1;
      fStack_10 = fVar1;
    } while (iVar2 != 0);
  }
  if (DAT_00635740 != 0) {
    pfVar3 = (float *)(DAT_00635744 + 0xc);
    iVar2 = DAT_00635740;
    do {
      if (pfVar3[-2] <= fStack_18) {
        fStack_18 = pfVar3[-2];
      }
      if (pfVar3[-1] <= fStack_14) {
        fStack_14 = pfVar3[-1];
      }
      if (*pfVar3 <= fStack_10) {
        fStack_10 = *pfVar3;
      }
      if (fStack_c <= pfVar3[1]) {
        fStack_c = pfVar3[1];
      }
      if (fStack_8 <= pfVar3[2]) {
        fStack_8 = pfVar3[2];
      }
      if (fStack_4 <= pfVar3[3]) {
        fStack_4 = pfVar3[3];
      }
      pfVar3 = pfVar3 + 0x80;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (DAT_00635750 != 0) {
    pfVar3 = (float *)(DAT_00635754 + 0xc);
    iVar2 = DAT_00635750;
    do {
      if (pfVar3[-2] <= fStack_18) {
        fStack_18 = pfVar3[-2];
      }
      if (pfVar3[-1] <= fStack_14) {
        fStack_14 = pfVar3[-1];
      }
      if (*pfVar3 <= fStack_10) {
        fStack_10 = *pfVar3;
      }
      thunk_FUN_004abea0(&fStack_c,&fStack_c,pfVar3 + 1);
      pfVar3 = pfVar3 + 0x80;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  *param_1 = (fStack_c + fStack_18) * 0.5;
  param_1[1] = (fStack_8 + fStack_14) * 0.5;
  param_1[2] = (fStack_4 + fStack_10) * 0.5;
  return;
}

