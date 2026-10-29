/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00409eac FUN_00409eac
 * Signature and identifiers may be inferred. Body: 00409eac-00409f00
 * Decompiler message: 
 */

void FUN_00409eac(int *param_1,byte *param_2,undefined1 *param_3)

{
  undefined4 local_104 [64];
  
  if (param_2 == (byte *)0x0) {
    FUN_00409738(&DAT_00409f04,0,param_3,&stack0xfffffffc);
  }
  else {
    FUN_00409738(param_2,param_2,param_3,&stack0xfffffffc);
  }
  FUN_00403bd0(param_1,local_104,0);
  return;
}

