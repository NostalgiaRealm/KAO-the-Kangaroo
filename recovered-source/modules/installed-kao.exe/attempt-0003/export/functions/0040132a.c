/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040132a thunk_FUN_0042ca60
 * Signature and identifiers may be inferred. Body: 0040132a-0040132e
 * Decompiler message: 
 */

void thunk_FUN_0042ca60(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = *param_1;
  *(undefined4 *)(iVar1 + 0x90) = 1;
  uVar2 = __ftol();
  *(undefined4 *)(iVar1 + 0x94) = uVar2;
  return;
}

