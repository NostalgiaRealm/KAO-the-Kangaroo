/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045ace4 FUN_0045ace4
 * Signature and identifiers may be inferred. Body: 0045ace4-0045acf4
 * Decompiler message: 
 */

void FUN_0045ace4(int *param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = *param_1;
  *(undefined4 *)(iVar1 + 0x14) = 0x35;
  *(undefined4 *)(iVar1 + 0x18) = param_2;
  (**(code **)*param_1)();
  return;
}

