/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046623c FUN_0046623c
 * Signature and identifiers may be inferred. Body: 0046623c-00466266
 * Decompiler message: 
 */

void FUN_0046623c(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = *(undefined4 **)(param_1 + 0x14);
  uVar2 = (*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x1000);
  puVar1[6] = uVar2;
  *puVar1 = uVar2;
  puVar1[1] = 0x1000;
  return;
}

