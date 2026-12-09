/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004100b8 reviewed_launcher_004100b8
 * Signature and identifiers may be inferred. Body: 004100b8-004100d8
 * Decompiler message: 
 */

undefined4 reviewed_launcher_004100b8(int *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = (**(code **)(*param_1 + 0x14))();
  (**(code **)(*param_1 + 0x54))(param_1,uVar1,param_2);
  return uVar1;
}

