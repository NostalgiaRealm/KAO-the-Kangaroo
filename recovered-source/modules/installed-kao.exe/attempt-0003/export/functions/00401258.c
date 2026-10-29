/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401258 thunk_FUN_00454550
 * Signature and identifiers may be inferred. Body: 00401258-0040125c
 * Decompiler message: 
 */

undefined4 thunk_FUN_00454550(int *param_1,uint param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  param_2 = param_2 % (uint)param_1[2];
  puVar3 = (undefined4 *)*param_1;
  uVar1 = puVar3[1];
  puVar2 = puVar3;
  if (uVar1 <= param_2) {
    do {
      puVar3 = puVar2 + 2;
      param_2 = param_2 - uVar1;
      uVar1 = puVar2[3];
      puVar2 = puVar3;
    } while (uVar1 <= param_2);
  }
  return *puVar3;
}

