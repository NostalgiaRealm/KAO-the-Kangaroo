/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004abbe0 FUN_004abbe0
 * Signature and identifiers may be inferred. Body: 004abbe0-004abe0c
 * Decompiler message: 
 */

void FUN_004abbe0(float *param_1)

{
  float fVar1;
  int iVar2;
  float *pfVar3;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  fVar1 = 3.37e+38;
  iVar2 = DAT_00635748 + DAT_00635738;
  local_10 = 3.37e+38;
  local_18 = 3.37e+38;
  local_14 = 3.37e+38;
  local_c = -3.37e+38;
  local_8 = -3.37e+38;
  local_4 = -3.37e+38;
  if (iVar2 != 0) {
    pfVar3 = (float *)(DAT_0063573c + 0xc);
    do {
      if (pfVar3[-2] <= local_18) {
        local_18 = pfVar3[-2];
      }
      if (pfVar3[-1] <= local_14) {
        local_14 = pfVar3[-1];
      }
      if (*pfVar3 <= fVar1) {
        fVar1 = *pfVar3;
      }
      if (local_c <= pfVar3[1]) {
        local_c = pfVar3[1];
      }
      if (local_8 <= pfVar3[2]) {
        local_8 = pfVar3[2];
      }
      if (local_4 <= pfVar3[3]) {
        local_4 = pfVar3[3];
      }
      pfVar3 = pfVar3 + 0x80;
      iVar2 = iVar2 + -1;
      local_10 = fVar1;
    } while (iVar2 != 0);
  }
  if (DAT_00635740 != 0) {
    pfVar3 = (float *)(DAT_00635744 + 0xc);
    iVar2 = DAT_00635740;
    do {
      if (pfVar3[-2] <= local_18) {
        local_18 = pfVar3[-2];
      }
      if (pfVar3[-1] <= local_14) {
        local_14 = pfVar3[-1];
      }
      if (*pfVar3 <= local_10) {
        local_10 = *pfVar3;
      }
      if (local_c <= pfVar3[1]) {
        local_c = pfVar3[1];
      }
      if (local_8 <= pfVar3[2]) {
        local_8 = pfVar3[2];
      }
      if (local_4 <= pfVar3[3]) {
        local_4 = pfVar3[3];
      }
      pfVar3 = pfVar3 + 0x80;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (DAT_00635750 != 0) {
    pfVar3 = (float *)(DAT_00635754 + 0xc);
    iVar2 = DAT_00635750;
    do {
      if (pfVar3[-2] <= local_18) {
        local_18 = pfVar3[-2];
      }
      if (pfVar3[-1] <= local_14) {
        local_14 = pfVar3[-1];
      }
      if (*pfVar3 <= local_10) {
        local_10 = *pfVar3;
      }
      thunk_FUN_004abea0(&local_c,&local_c,pfVar3 + 1);
      pfVar3 = pfVar3 + 0x80;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  *param_1 = (local_c + local_18) * 0.5;
  param_1[1] = (local_8 + local_14) * 0.5;
  param_1[2] = (local_4 + local_10) * 0.5;
  return;
}

