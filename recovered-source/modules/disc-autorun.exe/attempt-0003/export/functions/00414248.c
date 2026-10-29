/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00414248 FUN_00414248
 * Signature and identifiers may be inferred. Body: 00414248-004142a1
 * Decompiler message: 
 */

void FUN_00414248(int param_1,undefined4 *param_2,uint param_3)

{
  undefined4 extraout_ECX;
  uint local_c;
  
  local_c = param_3;
  local_c = FUN_00403d68((int)param_2);
  if ((int)local_c < 0x100) {
    FUN_004142a4(param_1,6,extraout_ECX);
    FUN_0041414c(param_1,&local_c,1);
  }
  else {
    FUN_004142a4(param_1,0xc,extraout_ECX);
    FUN_0041414c(param_1,&local_c,4);
  }
  FUN_0041414c(param_1,param_2,local_c);
  return;
}

