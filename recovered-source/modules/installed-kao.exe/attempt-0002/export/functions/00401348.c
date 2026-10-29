/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401348 thunk_FUN_00499640
 * Signature and identifiers may be inferred. Body: 00401348-0040134c
 * Decompiler message: 
 */

void thunk_FUN_00499640(int param_1)

{
  int iVar1;
  float10 fVar2;
  
  if (*(int *)(param_1 + 0x88) == 0) {
    fVar2 = (float10)fsin((float10)DAT_00557d3c * (float10)*(float *)(param_1 + 0x84) *
                          (float10)0.050265484);
    fVar2 = (fVar2 + (float10)1.0) * (float10)0.5;
  }
  else {
    iVar1 = __ftol();
    if (iVar1 == *(int *)(param_1 + 0x98)) {
      return;
    }
    *(int *)(param_1 + 0x98) = iVar1;
    iVar1 = FUN_004b5335();
    fVar2 = (float10)iVar1 * (float10)3.051944e-05;
  }
  fVar2 = ((float10)*(float *)(param_1 + 0x80) - (float10)*(float *)(param_1 + 0x7c)) * fVar2 +
          (float10)*(float *)(param_1 + 0x7c);
  *(float *)(param_1 + 0x10) = (float)(fVar2 * (float10)*(float *)(param_1 + 0x1c));
  *(float *)(param_1 + 0x14) = (float)(fVar2 * (float10)*(float *)(param_1 + 0x20));
  *(float *)(param_1 + 0x18) = (float)(fVar2 * (float10)*(float *)(param_1 + 0x24));
  return;
}

