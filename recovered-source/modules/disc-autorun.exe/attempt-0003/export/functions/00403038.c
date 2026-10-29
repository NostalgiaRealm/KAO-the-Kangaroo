/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00403038 FUN_00403038
 * Signature and identifiers may be inferred. Body: 00403038-0040304d
 * Decompiler message: 
 */

undefined4 FUN_00403038(int *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined1 in_ZF;
  
  FUN_00402ff0(*param_1);
  if ((bool)in_ZF) {
    uVar1 = FUN_0040297c();
    return uVar1;
  }
  return param_2;
}

