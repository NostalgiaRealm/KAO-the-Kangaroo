/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004237d0 FUN_004237d0
 * Signature and identifiers may be inferred. Body: 004237d0-00423806
 * Decompiler message: 
 */

undefined4 FUN_004237d0(int param_1,int param_2)

{
  float fVar1;
  
  fVar1 = *(float *)(param_2 + 0x20) - *(float *)(param_1 + 0x20);
  if (fVar1 < 0.0) {
    return 0xffffffff;
  }
  if (0.0 < fVar1) {
    return 1;
  }
  return 0;
}

