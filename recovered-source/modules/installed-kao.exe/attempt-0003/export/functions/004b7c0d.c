/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b7c0d FUN_004b7c0d
 * Signature and identifiers may be inferred. Body: 004b7c0d-004b7c30
 * Decompiler message: 
 */

undefined4 FUN_004b7c0d(int *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  do {
    *param_1 = *param_1 + 1;
    uVar1 = FUN_004b7bdc(param_2);
    iVar2 = FUN_004b3395(uVar1);
  } while (iVar2 != 0);
  return uVar1;
}

