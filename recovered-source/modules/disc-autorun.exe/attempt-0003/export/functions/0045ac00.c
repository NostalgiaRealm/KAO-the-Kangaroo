/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045ac00 FUN_0045ac00
 * Signature and identifiers may be inferred. Body: 0045ac00-0045ac33
 * Decompiler message: 
 */

undefined4 FUN_0045ac00(int *param_1)

{
  int iVar1;
  
  if ((param_1[4] < 0xca) || (0xd2 < param_1[4])) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  return *(undefined4 *)(*(int *)((int)param_1 + 0x1a6) + 0x10);
}

