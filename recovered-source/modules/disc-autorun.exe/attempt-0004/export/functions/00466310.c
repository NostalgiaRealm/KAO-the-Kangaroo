/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466310 FUN_00466310
 * Signature and identifiers may be inferred. Body: 00466310-0046634c
 * Decompiler message: 
 */

void FUN_00466310(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (*(int *)(param_1 + 0x14) == 0) {
    uVar2 = (*(code *)**(undefined4 **)(param_1 + 4))(param_1,0,0x1c);
    *(undefined4 *)(param_1 + 0x14) = uVar2;
  }
  iVar1 = *(int *)(param_1 + 0x14);
  *(code **)(iVar1 + 8) = FUN_0046623c;
  *(code **)(iVar1 + 0xc) = FUN_00466268;
  *(code **)(iVar1 + 0x10) = FUN_004662b0;
  *(undefined4 *)(iVar1 + 0x14) = param_2;
  return;
}

