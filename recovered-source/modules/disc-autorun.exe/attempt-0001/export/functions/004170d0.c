/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004170d0 FUN_004170d0
 * Signature and identifiers may be inferred. Body: 004170d0-00417129
 * Decompiler message: 
 */

void FUN_004170d0(int *param_1,undefined4 *param_2)

{
  byte abStack_134 [11];
  byte local_129 [33];
  byte local_108 [256];
  
  if (param_2 != (undefined4 *)0x0) {
    FUN_00416e40((int)param_1,(undefined4 *)abStack_134);
    FUN_00402abc((undefined4 *)local_129,0x20,0);
    FUN_00403d44(local_108,param_2,0xff);
    FUN_00402998(local_129,local_108,0x1f);
    FUN_00416e58(param_1,abStack_134);
  }
  return;
}

