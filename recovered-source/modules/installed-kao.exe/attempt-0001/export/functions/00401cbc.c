/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401cbc thunk_FUN_00477220
 * Signature and identifiers may be inferred. Body: 00401cbc-00401cc0
 * Decompiler message: 
 */

undefined4 thunk_FUN_00477220(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  if ((&DAT_0058d5c0)[param_1 * 0x38] == 0) {
    return 0;
  }
  puVar2 = (undefined4 *)(&DAT_0058d5c4 + param_1 * 0xe0);
  for (iVar1 = 0x1a; iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_2 = *puVar2;
    puVar2 = puVar2 + 1;
    param_2 = param_2 + 1;
  }
  return 1;
}

