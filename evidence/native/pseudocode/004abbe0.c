// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004abbe0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004abbe0(float *param_1)

{
  int iVar1;
  float *pfVar2;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  iVar1 = DAT_00635748 + DAT_00635738;
  local_10 = _DAT_004c7838;
  local_18 = 3.37e+38;
  local_14 = 3.37e+38;
  local_c = -3.37e+38;
  local_8 = -3.37e+38;
  local_4 = -3.37e+38;
  if (iVar1 != 0) {
    pfVar2 = (float *)(DAT_0063573c + 0xc);
    do {
      if (pfVar2[-2] <= local_18) {
        local_18 = pfVar2[-2];
      }
      if (pfVar2[-1] <= local_14) {
        local_14 = pfVar2[-1];
      }
      if (*pfVar2 <= local_10) {
        local_10 = *pfVar2;
      }
      if (local_c <= pfVar2[1]) {
        local_c = pfVar2[1];
      }
      if (local_8 <= pfVar2[2]) {
        local_8 = pfVar2[2];
      }
      if (local_4 <= pfVar2[3]) {
        local_4 = pfVar2[3];
      }
      pfVar2 = pfVar2 + 0x80;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  if (DAT_00635740 != 0) {
    pfVar2 = (float *)(DAT_00635744 + 0xc);
    iVar1 = DAT_00635740;
    do {
      if (pfVar2[-2] <= local_18) {
        local_18 = pfVar2[-2];
      }
      if (pfVar2[-1] <= local_14) {
        local_14 = pfVar2[-1];
      }
      if (*pfVar2 <= local_10) {
        local_10 = *pfVar2;
      }
      if (local_c <= pfVar2[1]) {
        local_c = pfVar2[1];
      }
      if (local_8 <= pfVar2[2]) {
        local_8 = pfVar2[2];
      }
      if (local_4 <= pfVar2[3]) {
        local_4 = pfVar2[3];
      }
      pfVar2 = pfVar2 + 0x80;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  if (DAT_00635750 != 0) {
    pfVar2 = (float *)(DAT_00635754 + 0xc);
    iVar1 = DAT_00635750;
    do {
      if (pfVar2[-2] <= local_18) {
        local_18 = pfVar2[-2];
      }
      if (pfVar2[-1] <= local_14) {
        local_14 = pfVar2[-1];
      }
      if (*pfVar2 <= local_10) {
        local_10 = *pfVar2;
      }
      thunk_FUN_004abea0(&local_c,&local_c,pfVar2 + 1);
      pfVar2 = pfVar2 + 0x80;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  *param_1 = (local_c + local_18) * _DAT_004c714c;
  param_1[1] = (local_8 + local_14) * _DAT_004c714c;
  param_1[2] = (local_4 + local_10) * _DAT_004c714c;
  return;
}


