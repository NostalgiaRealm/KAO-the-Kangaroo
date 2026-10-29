/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040149c thunk_FUN_00496940
 * Signature and identifiers may be inferred. Body: 0040149c-004014a0
 * Decompiler message: 
 */

void thunk_FUN_00496940(int param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  
  uVar3 = 0;
  if (*(int *)(param_1 + 0xc) != 0) {
    iVar2 = 0;
    do {
      puVar1 = (undefined4 *)(iVar2 + param_2);
      puVar4 = (undefined4 *)(*(int *)(param_1 + 0x18) + iVar2);
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 0x10;
      *puVar4 = *puVar1;
      puVar4[1] = puVar1[1];
      puVar4[2] = puVar1[2];
      puVar4[3] = puVar1[3];
    } while (uVar3 < *(uint *)(param_1 + 0xc));
  }
  return;
}

