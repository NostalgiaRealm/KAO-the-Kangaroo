/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401d61 thunk_FUN_004161c0
 * Signature and identifiers may be inferred. Body: 00401d61-00401d65
 * Decompiler message: 
 */

void thunk_FUN_004161c0(int param_1,undefined4 *param_2,undefined4 *param_3,int param_4,int param_5)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = (*(int *)(*(int *)(param_1 + 0x38) + 0x24 + param_4 * 0x28) + param_5) * 0x28;
  puVar2 = (undefined4 *)(*(int *)(param_1 + 0x88) + iVar1);
  *param_2 = *puVar2;
  param_2[1] = puVar2[1];
  param_2[2] = puVar2[2];
  puVar2 = (undefined4 *)(*(int *)(param_1 + 0x88) + 0xc + iVar1);
  *param_3 = *puVar2;
  param_3[1] = puVar2[1];
  param_3[2] = puVar2[2];
  return;
}

