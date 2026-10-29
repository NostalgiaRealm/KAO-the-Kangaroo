/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454ccc FUN_00454ccc
 * Signature and identifiers may be inferred. Body: 00454ccc-00454cf3
 * Decompiler message: 
 */

undefined4 FUN_00454ccc(int param_1,undefined4 param_2)

{
  undefined4 local_8;
  
  local_8 = param_2;
  if (*(short *)(param_1 + 0x23a) != 0) {
    (**(code **)(param_1 + 0x238))(*(undefined4 *)(param_1 + 0x23c),param_1,param_2,&local_8);
  }
  return local_8;
}

