/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a7cf0 FUN_004a7cf0
 * Signature and identifiers may be inferred. Body: 004a7cf0-004a7de9
 * Decompiler message: 
 */

void FUN_004a7cf0(int param_1)

{
  float *pfVar1;
  float *pfVar2;
  int iVar3;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  pfVar1 = *(float **)(param_1 + 0x38);
  local_18 = *pfVar1;
  local_14 = pfVar1[1];
  local_10 = pfVar1[2];
  local_c = *pfVar1;
  local_8 = pfVar1[1];
  local_4 = pfVar1[2];
  if (1 < *(uint *)(param_1 + 0x44)) {
    iVar3 = *(uint *)(param_1 + 0x44) - 1;
    do {
      pfVar2 = pfVar1 + 4;
      if (*pfVar2 <= local_18) {
        local_18 = *pfVar2;
      }
      if (pfVar1[5] <= local_14) {
        local_14 = pfVar1[5];
      }
      if (pfVar1[6] <= local_10) {
        local_10 = pfVar1[6];
      }
      if (local_c <= *pfVar2) {
        local_c = *pfVar2;
      }
      if (local_8 <= pfVar1[5]) {
        local_8 = pfVar1[5];
      }
      if (local_4 <= pfVar1[6]) {
        local_4 = pfVar1[6];
      }
      iVar3 = iVar3 + -1;
      pfVar1 = pfVar2;
    } while (iVar3 != 0);
  }
  *(float *)(param_1 + 4) = local_18;
  *(float *)(param_1 + 8) = local_14;
  *(float *)(param_1 + 0x10) = local_c;
  *(float *)(param_1 + 0xc) = local_10;
  *(float *)(param_1 + 0x14) = local_8;
  *(float *)(param_1 + 0x18) = local_4;
  return;
}

