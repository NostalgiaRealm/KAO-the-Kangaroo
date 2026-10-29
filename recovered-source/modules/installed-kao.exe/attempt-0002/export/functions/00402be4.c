/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402be4 thunk_FUN_00415540
 * Signature and identifiers may be inferred. Body: 00402be4-00402be8
 * Decompiler message: 
 */

void thunk_FUN_00415540(int *param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = 0;
  if (0 < *param_1) {
    puVar2 = (undefined4 *)(param_1[6] + 0x1c);
    do {
      *puVar2 = param_2;
      puVar2 = puVar2 + 8;
      iVar1 = iVar1 + 1;
    } while (iVar1 < *param_1);
  }
  return;
}

