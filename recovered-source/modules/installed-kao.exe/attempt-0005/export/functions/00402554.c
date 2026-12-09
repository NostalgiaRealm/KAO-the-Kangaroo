/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402554 reviewed_ilt_target_004110d0
 * Signature and identifiers may be inferred. Body: 00402554-00402558
 * Decompiler message: 
 */

void reviewed_ilt_target_004110d0(int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  iVar3 = *(int *)(param_1 + 0x40);
  puVar1 = param_2;
  puVar4 = (undefined4 *)(param_1 + 0x8c);
  for (iVar2 = 5; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar1;
    puVar1 = puVar1 + 1;
    puVar4 = puVar4 + 1;
  }
  iVar2 = 0;
  if (0 < *(int *)(param_1 + 0x3c)) {
    puVar1 = (undefined4 *)(iVar3 + 0x44);
    do {
      puVar4 = param_2;
      puVar5 = puVar1 + -5;
      for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar5 = *puVar4;
        puVar4 = puVar4 + 1;
        puVar5 = puVar5 + 1;
      }
      iVar2 = iVar2 + 1;
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      puVar1 = puVar1 + 0x18;
    } while (iVar2 < *(int *)(param_1 + 0x3c));
  }
  return;
}

