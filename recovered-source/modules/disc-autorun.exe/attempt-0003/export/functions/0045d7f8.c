/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045d7f8 FUN_0045d7f8
 * Signature and identifiers may be inferred. Body: 0045d7f8-0045d86b
 * Decompiler message: 
 */

void FUN_0045d7f8(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  
  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x40);
  *(undefined4 **)(param_1 + 0x1ae) = puVar1;
  *puVar1 = FUN_0045caa0;
  iVar2 = 0;
  puVar1 = puVar1 + 0xb;
  do {
    iVar2 = iVar2 + 1;
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  } while (iVar2 < 4);
  puVar1 = (undefined4 *)
           (*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,*(int *)(param_1 + 0x20) << 8);
  *(undefined4 **)(param_1 + 0x9c) = puVar1;
  for (iVar2 = 0; iVar2 < *(int *)(param_1 + 0x20); iVar2 = iVar2 + 1) {
    iVar3 = 0;
    do {
      *puVar1 = 0xffffffff;
      puVar1 = puVar1 + 1;
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0x40);
  }
  return;
}

