/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00403bd0 FUN_00403bd0
 * Signature and identifiers may be inferred. Body: 00403bd0-00403bfd
 * Decompiler message: 
 */

void FUN_00403bd0(int *param_1,undefined4 *param_2,uint param_3)

{
  undefined4 *puVar1;
  
  puVar1 = FUN_00403bac(param_3);
  if (param_2 != (undefined4 *)0x0) {
    FUN_00402844(param_2,puVar1,param_3);
  }
  FUN_00403ae8(param_1);
  *param_1 = (int)puVar1;
  return;
}

