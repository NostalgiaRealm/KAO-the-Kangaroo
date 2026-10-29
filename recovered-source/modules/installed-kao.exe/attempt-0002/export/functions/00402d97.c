/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d97 thunk_FUN_004a7cf0
 * Signature and identifiers may be inferred. Body: 00402d97-00402d9b
 * Decompiler message: 
 */

void thunk_FUN_004a7cf0(int param_1)

{
  float *pfVar1;
  float *pfVar2;
  int iVar3;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  pfVar1 = *(float **)(param_1 + 0x38);
  fStack_18 = *pfVar1;
  fStack_14 = pfVar1[1];
  fStack_10 = pfVar1[2];
  fStack_c = *pfVar1;
  fStack_8 = pfVar1[1];
  fStack_4 = pfVar1[2];
  if (1 < *(uint *)(param_1 + 0x44)) {
    iVar3 = *(uint *)(param_1 + 0x44) - 1;
    do {
      pfVar2 = pfVar1 + 4;
      if (*pfVar2 <= fStack_18) {
        fStack_18 = *pfVar2;
      }
      if (pfVar1[5] <= fStack_14) {
        fStack_14 = pfVar1[5];
      }
      if (pfVar1[6] <= fStack_10) {
        fStack_10 = pfVar1[6];
      }
      if (fStack_c <= *pfVar2) {
        fStack_c = *pfVar2;
      }
      if (fStack_8 <= pfVar1[5]) {
        fStack_8 = pfVar1[5];
      }
      if (fStack_4 <= pfVar1[6]) {
        fStack_4 = pfVar1[6];
      }
      iVar3 = iVar3 + -1;
      pfVar1 = pfVar2;
    } while (iVar3 != 0);
  }
  *(float *)(param_1 + 4) = fStack_18;
  *(float *)(param_1 + 8) = fStack_14;
  *(float *)(param_1 + 0x10) = fStack_c;
  *(float *)(param_1 + 0xc) = fStack_10;
  *(float *)(param_1 + 0x14) = fStack_8;
  *(float *)(param_1 + 0x18) = fStack_4;
  return;
}

