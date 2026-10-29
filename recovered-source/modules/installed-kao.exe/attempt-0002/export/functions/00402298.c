/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402298 thunk_FUN_0042cef0
 * Signature and identifiers may be inferred. Body: 00402298-0040229c
 * Decompiler message: 
 */

void thunk_FUN_0042cef0(int param_1,float *param_2)

{
  *(float *)(param_1 + 0x30) = *param_2 + *(float *)(param_1 + 0x30);
  *(float *)(param_1 + 0x34) = param_2[1] + *(float *)(param_1 + 0x34);
  *(float *)(param_1 + 0x38) = param_2[2] + *(float *)(param_1 + 0x38);
  return;
}

