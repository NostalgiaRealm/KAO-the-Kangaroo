/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00404128 FUN_00404128
 * Signature and identifiers may be inferred. Body: 00404128-00404191
 * Decompiler message: 
 */

undefined4 * FUN_00404128(undefined *param_1,int *param_2)

{
  undefined4 *local_10c;
  byte local_108 [252];
  undefined4 uStack_c;
  
  uStack_c = 0x404135;
  FUN_00403ae8(param_2);
  local_10c = (undefined4 *)0x404149;
  FUN_00405914(param_1,local_108,0xff);
  local_10c = (undefined4 *)0x404152;
  local_10c = (undefined4 *)FUN_00403d0c(param_2,local_108);
  while (local_108[0] == 0xff) {
    local_10c = (undefined4 *)0x404166;
    FUN_00405914(param_1,local_108,0xff);
    local_10c = (undefined4 *)0x0;
    FUN_00403d0c((int *)&local_10c,local_108);
    FUN_00403d70(param_2,local_10c);
    FUN_00403ae8((int *)&local_10c);
  }
  return local_10c;
}

