/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403175 thunk_FUN_0042ce90
 * Signature and identifiers may be inferred. Body: 00403175-00403179
 * Decompiler message: 
 */

void thunk_FUN_0042ce90(int param_1,float param_2)

{
  *(float *)(param_1 + 8) = param_2 * *(float *)(param_1 + 8);
  *(float *)(param_1 + 0x18) = param_2 * *(float *)(param_1 + 0x18);
  *(float *)(param_1 + 0x28) = param_2 * *(float *)(param_1 + 0x28);
  *(float *)(param_1 + 0x38) = param_2 * *(float *)(param_1 + 0x38);
  return;
}

