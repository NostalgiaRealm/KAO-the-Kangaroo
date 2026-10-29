/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00430ca0 FUN_00430ca0
 * Signature and identifiers may be inferred. Body: 00430ca0-00430cc1
 * Decompiler message: 
 */

undefined4 FUN_00430ca0(int param_1,int param_2)

{
  undefined4 uVar1;
  
  if (*(undefined4 **)(param_1 + 0x140) == (undefined4 *)0x0) {
    uVar1 = 0;
  }
  else {
    uVar1 = FUN_0040f860(*(undefined4 **)(param_1 + 0x140),param_2);
  }
  return uVar1;
}

