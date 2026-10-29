/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402892 thunk_FUN_0042ce50
 * Signature and identifiers may be inferred. Body: 00402892-00402896
 * Decompiler message: 
 */

void thunk_FUN_0042ce50(int param_1,float param_2)

{
  *(float *)(param_1 + 4) = param_2 * *(float *)(param_1 + 4);
  *(float *)(param_1 + 0x14) = param_2 * *(float *)(param_1 + 0x14);
  *(float *)(param_1 + 0x24) = param_2 * *(float *)(param_1 + 0x24);
  *(float *)(param_1 + 0x34) = param_2 * *(float *)(param_1 + 0x34);
  return;
}

