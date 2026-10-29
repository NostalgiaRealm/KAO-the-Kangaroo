/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040208b thunk_FUN_004513b0
 * Signature and identifiers may be inferred. Body: 0040208b-0040208f
 * Decompiler message: 
 */

void thunk_FUN_004513b0(int param_1)

{
  thunk_FUN_0044ef30(*(undefined4 *)(param_1 + 0x4c),*(undefined4 *)(param_1 + 0x50),
                     *(undefined4 *)(param_1 + 0x3c),*(undefined4 *)(param_1 + 0x38),
                     *(undefined4 *)(param_1 + 0x44));
  thunk_FUN_0044f8e0(*(undefined4 *)(param_1 + 0x54),*(undefined4 *)(param_1 + 0x58),
                     *(undefined4 *)(param_1 + 0x40));
  *(undefined4 *)(param_1 + 0x2c) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(undefined4 *)(param_1 + 0x34) = 0;
  *(undefined2 *)(param_1 + 0x48) = 0;
  return;
}

