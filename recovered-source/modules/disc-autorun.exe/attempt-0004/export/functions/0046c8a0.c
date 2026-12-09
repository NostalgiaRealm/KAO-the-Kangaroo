/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046c8a0 FUN_0046c8a0
 * Signature and identifiers may be inferred. Body: 0046c8a0-0046c8e0
 * Decompiler message: 
 */

void FUN_0046c8a0(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x6c);
  *(undefined4 **)(param_1 + 0x161) = puVar1;
  *puVar1 = &LAB_0046bd60;
  iVar2 = 0;
  puVar1 = puVar1 + 0xf;
  do {
    *puVar1 = 0;
    puVar1[-4] = 0;
    puVar1[8] = 0;
    puVar1[4] = 0;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 1;
  } while (iVar2 < 4);
  return;
}

