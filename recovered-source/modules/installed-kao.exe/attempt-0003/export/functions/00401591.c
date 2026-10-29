/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401591 thunk_FUN_004112c0
 * Signature and identifiers may be inferred. Body: 00401591-00401595
 * Decompiler message: 
 */

void thunk_FUN_004112c0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                       undefined4 param_5,undefined4 param_6)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 auStack_14 [4];
  undefined4 uStack_4;
  
  auStack_14[0] = param_2;
  auStack_14[1] = param_3;
  uStack_4 = param_6;
  auStack_14[3] = param_5;
  auStack_14[2] = param_4;
  iVar3 = *(int *)(param_1 + 0x40);
  puVar1 = auStack_14;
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
      puVar4 = auStack_14;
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

