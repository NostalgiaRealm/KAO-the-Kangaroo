/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004026df thunk_FUN_00407880
 * Signature and identifiers may be inferred. Body: 004026df-004026e3
 * Decompiler message: 
 */

void thunk_FUN_00407880(undefined4 *param_1,undefined4 *param_2)

{
  *(short *)(param_1 + 1) = *(short *)(param_2 + 3) << 3;
  *(short *)((int)param_1 + 6) = (*(short *)(param_2 + 4) + 0x1000) * 8;
  *(short *)(param_1 + 2) = *(short *)(param_2 + 5) << 3;
  param_1[0xd] = *param_2;
  param_1[0xe] = param_2[1];
  param_1[0xf] = param_2[2];
  param_1[0x11] = param_2[6];
  *param_1 = 0x24;
  return;
}

