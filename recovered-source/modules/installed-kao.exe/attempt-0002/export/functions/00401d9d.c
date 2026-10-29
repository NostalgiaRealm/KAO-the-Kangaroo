/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401d9d thunk_FUN_00496710
 * Signature and identifiers may be inferred. Body: 00401d9d-00401da1
 * Decompiler message: 
 */

void thunk_FUN_00496710(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)(param_1 + 0x24);
  for (iVar1 = 0x12; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = *param_2;
    param_2 = param_2 + 1;
    puVar2 = puVar2 + 1;
  }
  *(byte *)(param_1 + 0x6d) = *(byte *)(param_1 + 0x6d) | 0x40;
  return;
}

