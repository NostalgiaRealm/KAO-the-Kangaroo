/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004141c4 FUN_004141c4
 * Signature and identifiers may be inferred. Body: 004141c4-00414235
 * Decompiler message: 
 */

void FUN_004141c4(int param_1,int param_2,undefined4 param_3)

{
  int local_8;
  
  local_8 = param_2;
  if ((-0x81 < param_2) && (param_2 < 0x80)) {
    FUN_004142a4(param_1,2,param_3);
    FUN_0041414c(param_1,&local_8,1);
    return;
  }
  if ((param_2 < -0x8000) || (0x7fff < param_2)) {
    FUN_004142a4(param_1,4,param_3);
    FUN_0041414c(param_1,&local_8,4);
  }
  else {
    FUN_004142a4(param_1,3,param_3);
    FUN_0041414c(param_1,&local_8,2);
  }
  return;
}

