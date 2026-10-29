/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046b3a0 FUN_0046b3a0
 * Signature and identifiers may be inferred. Body: 0046b3a0-0046b3e1
 * Decompiler message: 
 */

void FUN_0046b3a0(int param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  
  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x6c);
  iVar3 = 0;
  *(undefined4 **)(param_1 + 0x161) = puVar1;
  *puVar1 = &LAB_0046a8f8;
  puVar2 = puVar1 + 0x13;
  do {
    iVar3 = iVar3 + 1;
    *puVar2 = 0;
    puVar2[4] = 0;
    puVar2 = puVar2 + 1;
  } while (iVar3 < 4);
  puVar1[0x10] = 0;
  return;
}

